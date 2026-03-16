#include "encode.h"

uint32_t encode_r(uint8_t opcode, uint8_t funct3, uint8_t funct7,
                  uint8_t rd, uint8_t rs1, uint8_t rs2) {
    return ((uint32_t)funct7 << 25) |
           ((uint32_t)rs2 << 20) |
           ((uint32_t)rs1 << 15) |
           ((uint32_t)funct3 << 12) |
           ((uint32_t)rd << 7) |
           opcode;
}

uint32_t encode_i(uint8_t opcode, uint8_t funct3, uint8_t rd, uint8_t rs1, int32_t imm) {
    uint32_t uimm = (uint32_t)imm & 0x0fffU;
    return (uimm << 20) |
           ((uint32_t)rs1 << 15) |
           ((uint32_t)funct3 << 12) |
           ((uint32_t)rd << 7) |
           opcode;
}

uint32_t encode_s(uint8_t opcode, uint8_t funct3, uint8_t rs1, uint8_t rs2, int32_t imm) {
    uint32_t uimm = (uint32_t)imm & 0x0fffU;
    return (((uimm >> 5) & 0x7fU) << 25) |
           ((uint32_t)rs2 << 20) |
           ((uint32_t)rs1 << 15) |
           ((uint32_t)funct3 << 12) |
           ((uimm & 0x1fU) << 7) |
           opcode;
}

uint32_t encode_b(uint8_t opcode, uint8_t funct3, uint8_t rs1, uint8_t rs2, int32_t imm) {
    uint32_t uimm = (uint32_t)imm & 0x1fffU;
    return (((uimm >> 12) & 0x1U) << 31) |
           (((uimm >> 5) & 0x3fU) << 25) |
           ((uint32_t)rs2 << 20) |
           ((uint32_t)rs1 << 15) |
           ((uint32_t)funct3 << 12) |
           (((uimm >> 1) & 0x0fU) << 8) |
           (((uimm >> 11) & 0x1U) << 7) |
           opcode;
}

uint32_t encode_j(uint8_t opcode, uint8_t rd, int32_t imm) {
    uint32_t uimm = (uint32_t)imm & 0x1fffffU;
    return (((uimm >> 20) & 0x1U) << 31) |
           (((uimm >> 1) & 0x03ffU) << 21) |
           (((uimm >> 11) & 0x1U) << 20) |
           (((uimm >> 12) & 0xffU) << 12) |
           ((uint32_t)rd << 7) |
           opcode;
}
