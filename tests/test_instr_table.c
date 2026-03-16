#include "instr_table.h"

#include <assert.h>
#include <stdio.h>

int main(void) {
    const InstrSpec *add = find_instruction("add");
    const InstrSpec *lw = find_instruction("lw");
    const InstrSpec *jal = find_instruction("jal");

    assert(add != 0);
    assert(add->format == FMT_R);
    assert(add->opcode == 0x33);
    assert(add->funct3 == 0x0);
    assert(add->funct7 == 0x00);

    assert(lw != 0);
    assert(lw->kind == KIND_LOAD);
    assert(lw->opcode == 0x03);
    assert(lw->funct3 == 0x2);

    assert(jal != 0);
    assert(jal->format == FMT_J);
    assert(jal->opcode == 0x6f);

    assert(find_instruction("not_real") == 0);
    assert(instruction_count() == 35);

    printf("test_instr_table passed\n");
    return 0;
}
