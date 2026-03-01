#include "code.h"
#include <stdint.h>

uint16_t assemble_c(uint16_t dest, uint16_t comp, uint16_t jump){
    uint16_t final_instruction = 0xE000;
    final_instruction |= (0b111 << 13);
    final_instruction |= (comp << 6);
    final_instruction |= (dest << 3);
    final_instruction |= (jump << 0);

    return final_instruction;
}

uint16_t assemble_a(uint16_t value){
    return (value & 0x7FFF);
}
