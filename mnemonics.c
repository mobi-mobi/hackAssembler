#include "mnemonics.h"
#include <stdint.h>
#include <string.h>
mnemonic comp_mnemonics[] = {
    {"0",   0b0101010}, {"1",   0b0111111}, {"-1",  0b0111010},
    {"D",   0b0001100}, {"A",   0b0110000}, {"!D",  0b0001101},
    {"!A",  0b0110001}, {"-D",  0b0001111}, {"-A",  0b0110011},
    {"D+1", 0b0011111}, {"A+1", 0b0110111}, {"D-1", 0b0001110},
    {"A-1", 0b0110010}, {"D+A", 0b0000010}, {"D-A", 0b0010011},
    {"A-D", 0b0000111}, {"D&A", 0b0000000}, {"D|A", 0b0010101},
    {"M",   0b1110000}, {"!M",  0b1110001}, {"-M",  0b1110011},
    {"M+1", 0b1110111}, {"M-1", 0b1110010}, {"D+M", 0b1000010},
    {"D-M", 0b1010011}, {"M-D", 0b1000111}, {"D&M", 0b1000000},
    {"D|M", 0b1010101}
};

// --- DESTINATION TABLE (3 bits) ---
mnemonic dest_mnemonics[] = {
    {"null", 0b000}, {"M",   0b001}, {"D",   0b010}, {"MD",  0b011},
    {"A",    0b100}, {"AM",  0b101}, {"AD",  0b110}, {"AMD", 0b111}
};

// --- JUMP TABLE (3 bits) ---
mnemonic jump_mnemonics[] = {
    {"null", 0b000}, {"JGT", 0b001}, {"JEQ", 0b010}, {"JGE", 0b011},
    {"JLT",  0b100}, {"JNE", 0b101}, {"JLE", 0b110}, {"JMP", 0b111}
};

uint16_t get_mnemonic_bit_value(char *mnemonic_string, uint8_t table_size, mnemonic *table, char *default_val){
    if(mnemonic_string[0] == '\0'){
        mnemonic_string = default_val;
    }

    for(int i = 0; i<table_size; i++){
        if(strcmp(mnemonic_string, table[i].string_value) == 0){
            return table[i].bits_value;
        }
    }

    return 0;

}

uint16_t get_dest_mnemonic_bit_value(char *dest_instr){
    int table_size = sizeof(dest_mnemonics) / sizeof(mnemonic);
    return get_mnemonic_bit_value(dest_instr, table_size, dest_mnemonics, "null");
}

uint16_t get_comp_mnemonic_bit_value(char *comp_instr){
    int table_size = sizeof(comp_mnemonics) / sizeof(mnemonic);
    return get_mnemonic_bit_value(comp_instr, table_size, comp_mnemonics, "0");
}

uint16_t get_jump_mnemonic_bit_value(char *jump_instr){
    int table_size = sizeof(jump_mnemonics) / sizeof(mnemonic);
    return get_mnemonic_bit_value(jump_instr, table_size, jump_mnemonics, "null");
}
