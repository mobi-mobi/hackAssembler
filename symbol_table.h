#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H
#define MAX_SYMBOLS 4200
#include <stdint.h>
typedef struct{
    char name[52];
    int value;
} symbol;

void sym_table_init();
int sym_table_add(char *sym_name, int ram_value);
int contains_symbol(char *name);
int get_symbol_RAM_value(char *name);

#endif
