#ifndef PARSER_H
#define PARSER_H

#include <stdint.h>
typedef struct{
    char dest[4];
    char comp[4];
    char jump[4];
}c_instruction;

void clean_line(char *line);
c_instruction parse_c_instruction(char *line);
uint16_t parse_a_instruction(char *line);
char *parse_label_name(char *line);

#endif
