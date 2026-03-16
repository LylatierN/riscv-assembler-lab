#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    FMT_R,
    FMT_I,
    FMT_S,
    FMT_B,
    FMT_J
} InstrFormat;

typedef enum {
    KIND_R,
    KIND_I_IMM,
    KIND_I_SHIFT,
    KIND_LOAD,
    KIND_STORE,
    KIND_BRANCH,
    KIND_JAL,
    KIND_JALR
} InstrKind;

typedef struct {
    const char *mnemonic;
    InstrFormat format;
    InstrKind kind;
    uint8_t opcode;
    uint8_t funct3;
    uint8_t funct7;
} InstrSpec;

const InstrSpec *find_instruction(const char *mnemonic);
size_t instruction_count(void);

#endif
