#include "parser.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    ParsedLine line;

    assert(parse_line("loop: add x1, x2, x3 # comment", &line) == 0);
    assert(line.has_label == 1);
    assert(strcmp(line.label, "loop") == 0);
    assert(line.has_instruction == 1);
    assert(strcmp(line.mnemonic, "add") == 0);
    assert(line.operand_count == 3);
    assert(strcmp(line.operands[0], "x1") == 0);
    assert(strcmp(line.operands[1], "x2") == 0);
    assert(strcmp(line.operands[2], "x3") == 0);

    assert(parse_line("lw x10, -16(x2)", &line) == 0);
    assert(line.has_label == 0);
    assert(line.has_instruction == 1);
    assert(strcmp(line.mnemonic, "lw") == 0);
    assert(line.operand_count == 2);
    assert(strcmp(line.operands[0], "x10") == 0);
    assert(strcmp(line.operands[1], "-16(x2)") == 0);

    assert(parse_line("done:", &line) == 0);
    assert(line.has_label == 1);
    assert(strcmp(line.label, "done") == 0);
    assert(line.has_instruction == 0);

    assert(parse_line("   # only comment", &line) == 0);
    assert(line.has_label == 0);
    assert(line.has_instruction == 0);

    printf("test_parser passed\n");
    return 0;
}
