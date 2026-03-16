#include "symbols.h"

#include <string.h>

void symbols_init(SymbolTable *table) {
    if (table != 0) {
        table->count = 0;
    }
}

int symbols_add(SymbolTable *table, const char *label, uint32_t address) {
    uint32_t ignored_address;

    if (table == 0 || label == 0 || label[0] == '\0') {
        return -1;
    }

    if (symbols_find(table, label, &ignored_address) == 0) {
        return -1;
    }

    if (table->count >= MAX_SYMBOLS || strlen(label) >= MAX_SYMBOL_NAME) {
        return -1;
    }

    strcpy(table->entries[table->count].name, label);
    table->entries[table->count].address = address;
    ++table->count;

    return 0;
}

int symbols_find(const SymbolTable *table, const char *label, uint32_t *address_out) {
    if (table == 0 || label == 0) {
        return -1;
    }

    for (size_t i = 0; i < table->count; ++i) {
        if (strcmp(table->entries[i].name, label) == 0) {
            if (address_out != 0) {
                *address_out = table->entries[i].address;
            }
            return 0;
        }
    }

    return -1;
}
