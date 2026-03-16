#include "encode.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
    uint32_t add_word = encode_r(0x33, 0x0, 0x00, 1, 2, 3);
    uint32_t addi_word = encode_i(0x13, 0x0, 5, 6, -1);
    uint32_t sw_word = encode_s(0x23, 0x2, 2, 10, 8);
    uint32_t beq_word = encode_b(0x63, 0x0, 1, 2, 16);
    uint32_t jal_word = encode_j(0x6f, 1, 32);

    assert(add_word == 0x003100b3U);
    assert(addi_word == 0xfff30293U);
    assert(sw_word == 0x00a12423U);
    assert(beq_word == 0x00208863U);
    assert(jal_word == 0x020000efU);

    printf("test_encode passed\n");
    return 0;
}
