#include "assembler.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void write_input_file(const char *path) {
    FILE *file = fopen(path, "w");
    assert(file != 0);

    fputs("start:\n", file);
    fputs("  addi x1, x0, 5\n", file);
    fputs("  addi x2, x0, 10\n", file);
    fputs("loop: add x3, x1, x2\n", file);
    fputs("  beq x3, x0, done\n", file);
    fputs("  jal x0, loop\n", file);
    fputs("done: jalr x0, x1, 0\n", file);

    fclose(file);
}

int main(void) {
    const char *input_path = "tests/tmp_test_assembler_input.s";
    const char *output_path = "tests/tmp_test_assembler_output.hex";
    const char *expected[] = {
        "00500093",
        "00a00113",
        "002081b3",
        "00018463",
        "ff9ff06f",
        "00008067"
    };
    char line[128];
    FILE *output;

    write_input_file(input_path);
    assert(assemble_file(input_path, output_path) == 0);

    output = fopen(output_path, "r");
    assert(output != 0);

    for (size_t i = 0; i < sizeof(expected) / sizeof(expected[0]); ++i) {
        assert(fgets(line, sizeof(line), output) != 0);
        line[strcspn(line, "\r\n")] = '\0';
        assert(strcmp(line, expected[i]) == 0);
    }

    assert(fgets(line, sizeof(line), output) == 0);
    fclose(output);

    remove(input_path);
    remove(output_path);

    printf("test_assembler passed\n");
    return 0;
}
