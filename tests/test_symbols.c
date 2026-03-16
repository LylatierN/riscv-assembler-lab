#include "symbols.h"

#include <assert.h>
#include <stdio.h>

int main(void) {
    SymbolTable table;
    uint32_t address = 0;

    symbols_init(&table);

    assert(symbols_add(&table, "start", 0) == 0);
    assert(symbols_add(&table, "loop", 12) == 0);
    assert(symbols_add(&table, "loop", 24) == -1);

    assert(symbols_find(&table, "start", &address) == 0);
    assert(address == 0);

    assert(symbols_find(&table, "loop", &address) == 0);
    assert(address == 12);

    assert(symbols_find(&table, "missing", &address) == -1);

    printf("test_symbols passed\n");
    return 0;
}
