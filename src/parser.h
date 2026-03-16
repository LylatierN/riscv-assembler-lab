#ifndef PARSER_H
#define PARSER_H

#define MAX_LABEL_LEN 64
#define MAX_MNEMONIC_LEN 16
#define MAX_OPERANDS 4
#define MAX_OPERAND_LEN 64

typedef struct {
    char label[MAX_LABEL_LEN];
    char mnemonic[MAX_MNEMONIC_LEN];
    char operands[MAX_OPERANDS][MAX_OPERAND_LEN];
    int operand_count;
    int has_label;
    int has_instruction;
} ParsedLine;

int parse_line(const char *line, ParsedLine *out);

#endif
