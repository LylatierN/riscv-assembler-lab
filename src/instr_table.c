#include "instr_table.h"

#include <string.h>

static const InstrSpec INSTRUCTION_TABLE[] = {
    {"add", FMT_R, KIND_R, 0x33, 0x0, 0x00},
    {"sub", FMT_R, KIND_R, 0x33, 0x0, 0x20},
    {"sll", FMT_R, KIND_R, 0x33, 0x1, 0x00},
    {"slt", FMT_R, KIND_R, 0x33, 0x2, 0x00},
    {"sltu", FMT_R, KIND_R, 0x33, 0x3, 0x00},
    {"xor", FMT_R, KIND_R, 0x33, 0x4, 0x00},
    {"srl", FMT_R, KIND_R, 0x33, 0x5, 0x00},
    {"sra", FMT_R, KIND_R, 0x33, 0x5, 0x20},
    {"or", FMT_R, KIND_R, 0x33, 0x6, 0x00},
    {"and", FMT_R, KIND_R, 0x33, 0x7, 0x00},

    {"addi", FMT_I, KIND_I_IMM, 0x13, 0x0, 0x00},
    {"slti", FMT_I, KIND_I_IMM, 0x13, 0x2, 0x00},
    {"sltiu", FMT_I, KIND_I_IMM, 0x13, 0x3, 0x00},
    {"xori", FMT_I, KIND_I_IMM, 0x13, 0x4, 0x00},
    {"ori", FMT_I, KIND_I_IMM, 0x13, 0x6, 0x00},
    {"andi", FMT_I, KIND_I_IMM, 0x13, 0x7, 0x00},
    {"slli", FMT_I, KIND_I_SHIFT, 0x13, 0x1, 0x00},
    {"srli", FMT_I, KIND_I_SHIFT, 0x13, 0x5, 0x00},
    {"srai", FMT_I, KIND_I_SHIFT, 0x13, 0x5, 0x20},

    {"lb", FMT_I, KIND_LOAD, 0x03, 0x0, 0x00},
    {"lh", FMT_I, KIND_LOAD, 0x03, 0x1, 0x00},
    {"lw", FMT_I, KIND_LOAD, 0x03, 0x2, 0x00},
    {"lbu", FMT_I, KIND_LOAD, 0x03, 0x4, 0x00},
    {"lhu", FMT_I, KIND_LOAD, 0x03, 0x5, 0x00},

    {"sb", FMT_S, KIND_STORE, 0x23, 0x0, 0x00},
    {"sh", FMT_S, KIND_STORE, 0x23, 0x1, 0x00},
    {"sw", FMT_S, KIND_STORE, 0x23, 0x2, 0x00},

    {"beq", FMT_B, KIND_BRANCH, 0x63, 0x0, 0x00},
    {"bne", FMT_B, KIND_BRANCH, 0x63, 0x1, 0x00},
    {"blt", FMT_B, KIND_BRANCH, 0x63, 0x4, 0x00},
    {"bge", FMT_B, KIND_BRANCH, 0x63, 0x5, 0x00},
    {"bltu", FMT_B, KIND_BRANCH, 0x63, 0x6, 0x00},
    {"bgeu", FMT_B, KIND_BRANCH, 0x63, 0x7, 0x00},

    {"jal", FMT_J, KIND_JAL, 0x6f, 0x0, 0x00},
    {"jalr", FMT_I, KIND_JALR, 0x67, 0x0, 0x00}
};

const InstrSpec *find_instruction(const char *mnemonic) {
    size_t count = instruction_count();
    for (size_t i = 0; i < count; ++i) {
        if (strcmp(INSTRUCTION_TABLE[i].mnemonic, mnemonic) == 0) {
            return &INSTRUCTION_TABLE[i];
        }
    }
    return 0;
}

size_t instruction_count(void) {
    return sizeof(INSTRUCTION_TABLE) / sizeof(INSTRUCTION_TABLE[0]);
}
