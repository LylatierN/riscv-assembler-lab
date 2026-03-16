#ifndef SYMBOLS_H
#define SYMBOLS_H

#include <stddef.h>
#include <stdint.h>

#define MAX_SYMBOLS 1024
#define MAX_SYMBOL_NAME 64

typedef struct {
    char name[MAX_SYMBOL_NAME];
    uint32_t address;
} Symbol;

typedef struct {
    Symbol entries[MAX_SYMBOLS];
    size_t count;
} SymbolTable;

void symbols_init(SymbolTable *table);
int symbols_add(SymbolTable *table, const char *label, uint32_t address);
int symbols_find(const SymbolTable *table, const char *label, uint32_t *address_out);

#endif
