#include "symbol_table.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

symbol *symbol_table = NULL;
uint16_t symbol_count = 0;

void sym_table_init(){
    int table_size = sizeof(symbol) * MAX_SYMBOLS;
    symbol_table = (symbol *)malloc(table_size);

    sym_table_add("R0", 0);
    sym_table_add("R1", 1);
    sym_table_add("R2", 2);
    sym_table_add("R3", 3);
    sym_table_add("R4", 4);
    sym_table_add("R5", 5);
    sym_table_add("R6", 6);
    sym_table_add("R7", 7);
    sym_table_add("R8", 8);
    sym_table_add("R9", 9);
    sym_table_add("R10", 10);
    sym_table_add("R11", 11);
    sym_table_add("R12", 12);
    sym_table_add("R13", 13);
    sym_table_add("R14", 14);
    sym_table_add("R15", 15);
    sym_table_add("SCREEN", 16384);
    sym_table_add("KBD", 24576);
    sym_table_add("SP", 0);
    sym_table_add("LCL", 1);
    sym_table_add("ARG", 2);
    sym_table_add("THIS", 3);
    sym_table_add("THAT", 4);
}

int sym_table_add(char *sym_name, int ram_value){
    if(symbol_table == NULL || ram_value < 0){
        return 0;
    }

    if(symbol_count >= MAX_SYMBOLS){
        return 0;
    }

    symbol new_symbol = {"", 0};

    strcpy(new_symbol.name, sym_name);
    new_symbol.value = ram_value;

    symbol_table[symbol_count] = new_symbol;
    printf("\nnew symbol added: %s, value: %d", new_symbol.name, new_symbol.value);
    symbol_count++;

    return 1;
}

int contains_symbol(char *name){
    for(int i = 0; i<symbol_count; i++){
        if(strcmp(symbol_table[i].name, name) == 0){
            return 1;
        }
    }

    return 0;
}

int get_symbol_RAM_value(char *name){
    for(int i = 0; i<symbol_count; i++){
        if(strcmp(symbol_table[i].name, name) == 0){
            return symbol_table[i].value;
        }
    }

    return -1;
}
