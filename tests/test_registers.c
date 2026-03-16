#include "registers.h"

#include <assert.h>
#include <stdio.h>

int main(void) {
    assert(parse_register("x0") == 0);
    assert(parse_register("x5") == 5);
    assert(parse_register("x31") == 31);

    assert(parse_register("x32") == -1);
    assert(parse_register("a0") == -1);
    assert(parse_register("x-1") == -1);
    assert(parse_register("x") == -1);
    assert(parse_register(0) == -1);

    printf("test_registers passed\n");
    return 0;
}
