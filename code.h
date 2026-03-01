#ifndef CODE_H
#define CODE_H

#include <stdint.h>

uint16_t assemble_c(uint16_t comp, uint16_t dest, uint16_t jump);

uint16_t assemble_a(uint16_t value);

#endif
