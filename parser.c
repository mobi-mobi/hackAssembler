#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "parser.h"
#include "symbol_table.h"

int next_var_address = 16;

void clean_line(char *line){


    char *comment = strstr(line, "//");
    if(comment){
        *comment = '\0';
    }

    char *lineReader = line;

    while(*lineReader){
        if(!isspace(*lineReader)){
            *line++ = *lineReader;
        }
        lineReader++;
    }
    *line='\0';
}

c_instruction parse_c_instruction(char *line){
    //D=D+1;JMP
    c_instruction instruction = {"", "", ""};

    char *equals_char = strchr(line, '=');
    char *semicolon_char = strchr(line, ';');

    if(equals_char){
        int len = equals_char - line;
        if(len < 4){
            strncpy(instruction.dest, line, len);
            instruction.dest[len] = '\0';
        }

        line = equals_char + 1;
    }

    if(semicolon_char){
        strncpy(instruction.jump, semicolon_char+1, 3);
        instruction.jump[3] = '\0';

        *semicolon_char = '\0';
    }

    strcpy(instruction.comp, line);

    return instruction;
}

uint16_t parse_a_instruction(char *line){
    if(!isdigit(line[1])){
        if(!contains_symbol((line + 1))){
            sym_table_add((line+1), next_var_address);
            next_var_address++;
        }
        int symbol_value = get_symbol_RAM_value((line + 1));
        printf("\n%s symbol value: %d", line, symbol_value);
        return (uint16_t)symbol_value;
    }
    return (uint16_t)atoi(line+1);
}

char *parse_label_name(char *line){
    char *closing_bracket = strchr(line, ')');
    if(closing_bracket == NULL){
        return "";
    }
    *closing_bracket = '\0';
    return (line + 1);
}
