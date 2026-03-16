#include "assembler.h"

#include "encode.h"
#include "instr_table.h"
#include "parser.h"
#include "registers.h"
#include "symbols.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_BUFFER_SIZE 512

static int parse_immediate(const char *text, int32_t *value_out) {
	char *end = 0;
	long value;

	if (text == 0 || value_out == 0 || text[0] == '\0') {
		return -1;
	}

	value = strtol(text, &end, 0);
	if (*end != '\0') {
		return -1;
	}

	*value_out = (int32_t)value;
	return 0;
}

static int fits_signed_bits(int32_t value, int bits) {
	int64_t min_value = -((int64_t)1 << (bits - 1));
	int64_t max_value = ((int64_t)1 << (bits - 1)) - 1;
	return (int64_t)value >= min_value && (int64_t)value <= max_value;
}

static int parse_memory_operand(const char *text, int32_t *offset_out, int *base_reg_out) {
	const char *left_paren;
	const char *right_paren;
	char offset_text[64];
	char reg_text[64];
	size_t offset_len;
	size_t reg_len;

	if (text == 0 || offset_out == 0 || base_reg_out == 0) {
		return -1;
	}

	left_paren = strchr(text, '(');
	right_paren = strchr(text, ')');
	if (left_paren == 0 || right_paren == 0 || right_paren < left_paren) {
		return -1;
	}

	offset_len = (size_t)(left_paren - text);
	reg_len = (size_t)(right_paren - left_paren - 1);
	if (reg_len == 0 || offset_len >= sizeof(offset_text) || reg_len >= sizeof(reg_text) || right_paren[1] != '\0') {
		return -1;
	}

	memcpy(offset_text, text, offset_len);
	offset_text[offset_len] = '\0';
	memcpy(reg_text, left_paren + 1, reg_len);
	reg_text[reg_len] = '\0';

	if (offset_text[0] == '\0') {
		*offset_out = 0;
	} else if (parse_immediate(offset_text, offset_out) != 0) {
		return -1;
	}

	*base_reg_out = parse_register(reg_text);
	return *base_reg_out >= 0 ? 0 : -1;
}

static int resolve_target(const char *text, const SymbolTable *symbols, uint32_t pc, int32_t *offset_out) {
	int32_t value;
	uint32_t address;

	if (parse_immediate(text, &value) == 0) {
		*offset_out = value;
		return 0;
	}

	if (symbols_find(symbols, text, &address) != 0) {
		return -1;
	}

	*offset_out = (int32_t)address - (int32_t)pc;
	return 0;
}

static int assemble_instruction(const ParsedLine *line, const SymbolTable *symbols,
								uint32_t pc, uint32_t *word_out) {
	const InstrSpec *spec = find_instruction(line->mnemonic);
	int rd;
	int rs1;
	int rs2;
	int base_reg;
	int32_t imm;

	if (spec == 0) {
		fprintf(stderr, "Unknown instruction: %s\n", line->mnemonic);
		return -1;
	}

	switch (spec->kind) {
		case KIND_R:
			if (line->operand_count != 3) {
				return -1;
			}
			rd = parse_register(line->operands[0]);
			rs1 = parse_register(line->operands[1]);
			rs2 = parse_register(line->operands[2]);
			if (rd < 0 || rs1 < 0 || rs2 < 0) {
				return -1;
			}
			*word_out = encode_r(spec->opcode, spec->funct3, spec->funct7,
								 (uint8_t)rd, (uint8_t)rs1, (uint8_t)rs2);
			return 0;

		case KIND_I_IMM:
			if (line->operand_count != 3) {
				return -1;
			}
			rd = parse_register(line->operands[0]);
			rs1 = parse_register(line->operands[1]);
			if (rd < 0 || rs1 < 0 || parse_immediate(line->operands[2], &imm) != 0 || !fits_signed_bits(imm, 12)) {
				return -1;
			}
			*word_out = encode_i(spec->opcode, spec->funct3, (uint8_t)rd, (uint8_t)rs1, imm);
			return 0;

		case KIND_I_SHIFT:
			if (line->operand_count != 3) {
				return -1;
			}
			rd = parse_register(line->operands[0]);
			rs1 = parse_register(line->operands[1]);
			if (rd < 0 || rs1 < 0 || parse_immediate(line->operands[2], &imm) != 0 || imm < 0 || imm > 31) {
				return -1;
			}
			imm = ((int32_t)spec->funct7 << 5) | imm;
			*word_out = encode_i(spec->opcode, spec->funct3, (uint8_t)rd, (uint8_t)rs1, imm);
			return 0;

		case KIND_LOAD:
			if (line->operand_count != 2) {
				return -1;
			}
			rd = parse_register(line->operands[0]);
			if (rd < 0 || parse_memory_operand(line->operands[1], &imm, &base_reg) != 0 || !fits_signed_bits(imm, 12)) {
				return -1;
			}
			*word_out = encode_i(spec->opcode, spec->funct3, (uint8_t)rd, (uint8_t)base_reg, imm);
			return 0;

		case KIND_STORE:
			if (line->operand_count != 2) {
				return -1;
			}
			rs2 = parse_register(line->operands[0]);
			if (rs2 < 0 || parse_memory_operand(line->operands[1], &imm, &base_reg) != 0 || !fits_signed_bits(imm, 12)) {
				return -1;
			}
			*word_out = encode_s(spec->opcode, spec->funct3, (uint8_t)base_reg, (uint8_t)rs2, imm);
			return 0;

		case KIND_BRANCH:
			if (line->operand_count != 3) {
				return -1;
			}
			rs1 = parse_register(line->operands[0]);
			rs2 = parse_register(line->operands[1]);
			if (rs1 < 0 || rs2 < 0 || resolve_target(line->operands[2], symbols, pc, &imm) != 0 || (imm % 2) != 0 || !fits_signed_bits(imm, 13)) {
				return -1;
			}
			*word_out = encode_b(spec->opcode, spec->funct3, (uint8_t)rs1, (uint8_t)rs2, imm);
			return 0;

		case KIND_JAL:
			if (line->operand_count == 1) {
				rd = 1;
				if (resolve_target(line->operands[0], symbols, pc, &imm) != 0) {
					return -1;
				}
			} else if (line->operand_count == 2) {
				rd = parse_register(line->operands[0]);
				if (rd < 0 || resolve_target(line->operands[1], symbols, pc, &imm) != 0) {
					return -1;
				}
			} else {
				return -1;
			}
			if ((imm % 2) != 0 || !fits_signed_bits(imm, 21)) {
				return -1;
			}
			*word_out = encode_j(spec->opcode, (uint8_t)rd, imm);
			return 0;

		case KIND_JALR:
			if (line->operand_count == 2) {
				rd = parse_register(line->operands[0]);
				if (rd < 0 || parse_memory_operand(line->operands[1], &imm, &base_reg) != 0 || !fits_signed_bits(imm, 12)) {
					return -1;
				}
				*word_out = encode_i(spec->opcode, spec->funct3, (uint8_t)rd, (uint8_t)base_reg, imm);
				return 0;
			}

			if (line->operand_count != 3) {
				return -1;
			}
			rd = parse_register(line->operands[0]);
			rs1 = parse_register(line->operands[1]);
			if (rd < 0 || rs1 < 0 || parse_immediate(line->operands[2], &imm) != 0 || !fits_signed_bits(imm, 12)) {
				return -1;
			}
			*word_out = encode_i(spec->opcode, spec->funct3, (uint8_t)rd, (uint8_t)rs1, imm);
			return 0;
	}

	return -1;
}

static int run_pass1(FILE *input, SymbolTable *symbols) {
	char line[LINE_BUFFER_SIZE];
	ParsedLine parsed;
	uint32_t pc = 0;
	int line_number = 0;

	while (fgets(line, sizeof(line), input) != 0) {
		++line_number;
		if (parse_line(line, &parsed) != 0) {
			fprintf(stderr, "Parse error on line %d during pass 1\n", line_number);
			return -1;
		}

		if (parsed.has_label && symbols_add(symbols, parsed.label, pc) != 0) {
			fprintf(stderr, "Duplicate or invalid label '%s' on line %d\n", parsed.label, line_number);
			return -1;
		}

		if (parsed.has_instruction) {
			pc += 4;
		}
	}

	return 0;
}

static int run_pass2(FILE *input, FILE *output, const SymbolTable *symbols) {
	char line[LINE_BUFFER_SIZE];
	ParsedLine parsed;
	uint32_t pc = 0;
	uint32_t word = 0;
	int line_number = 0;

	while (fgets(line, sizeof(line), input) != 0) {
		++line_number;
		if (parse_line(line, &parsed) != 0) {
			fprintf(stderr, "Parse error on line %d during pass 2\n", line_number);
			return -1;
		}

		if (!parsed.has_instruction) {
			continue;
		}

		if (assemble_instruction(&parsed, symbols, pc, &word) != 0) {
			fprintf(stderr, "Assembly error on line %d: %s\n", line_number, parsed.mnemonic);
			return -1;
		}

		fprintf(output, "%08x\n", word);
		pc += 4;
	}

	return 0;
}

int assemble_file(const char *input_path, const char *output_path) {
	FILE *input = 0;
	FILE *output = 0;
	SymbolTable symbols;
	int status = -1;

	if (input_path == 0 || output_path == 0) {
		return -1;
	}

	symbols_init(&symbols);

	input = fopen(input_path, "r");
	if (input == 0) {
		fprintf(stderr, "Unable to open input file: %s\n", input_path);
		return -1;
	}

	if (run_pass1(input, &symbols) != 0) {
		fclose(input);
		return -1;
	}
	fclose(input);

	input = fopen(input_path, "r");
	if (input == 0) {
		fprintf(stderr, "Unable to reopen input file: %s\n", input_path);
		return -1;
	}

	output = fopen(output_path, "w");
	if (output == 0) {
		fprintf(stderr, "Unable to open output file: %s\n", output_path);
		fclose(input);
		return -1;
	}

	if (run_pass2(input, output, &symbols) == 0) {
		status = 0;
	}

	fclose(input);
	fclose(output);
	return status;
}
