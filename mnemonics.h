#ifndef MNEMONICS_H
#define MNEMONICS_H
#include <stdint.h>

typedef struct{
    char string_value[7];
    uint16_t bits_value;
} mnemonic;

uint16_t get_mnemonic_bit_value(char *mnemonic_string, uint8_t table_size, mnemonic *table, char *default_val);

uint16_t get_dest_mnemonic_bit_value(char *dest_instr);
uint16_t get_comp_mnemonic_bit_value(char *comp_instr);

uint16_t get_jump_mnemonic_bit_value(char *jump_instr);

#endif
