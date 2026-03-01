#include <stdint.h>
#include <stdio.h>
#include <strings.h>
#include "parser.h"
#include "mnemonics.h"
#include "code.h"
#include "symbol_table.h"

void uint16_to_binary_string(uint16_t value, char *output);

int main(int argc, char *args[]){
    uint16_t instruction_counter = 0;

    FILE *hackFile = fopen(args[2], "w");

    FILE *file = fopen(args[1], "r");
    char buff[256];

    if(file == NULL){
        perror("Error during input file opening");
        return 1;
    }

    sym_table_init();

    while(fgets(buff, sizeof(buff), file) != NULL){
        clean_line(buff);
        if(buff[0] == '\0' || buff[0] == '\n'){
            continue;
        }

        if(buff[0] == '('){
            //printf("\nlabel found!");
            char *label_name = parse_label_name(buff);
            if(!contains_symbol(label_name)){
                sym_table_add(label_name, instruction_counter);
                //printf("\n%s", label_name);
                continue;
            }
        }
        instruction_counter++;
    }
    instruction_counter = 0;

    rewind(file);

    while(fgets(buff, sizeof(buff), file) != NULL){
        clean_line(buff);
        if(buff[0] == '\0' || buff[0] == '\n'){
            continue;
        }

        char outputBuff[20];
        if(buff[0] == '('){
            continue;
        }

        if(buff[0] == '@'){
            uint16_t adress_val = parse_a_instruction(buff);
            uint16_t binary_a_instruction = assemble_a(adress_val);
            uint16_to_binary_string(binary_a_instruction, outputBuff);
            printf("\na instr: %s", outputBuff);
            fprintf(hackFile, "%s\n", outputBuff);
        }else{
            c_instruction c_instr = parse_c_instruction(buff);
            printf("\ndest:%s, comp:%s, jump:%s", c_instr.dest, c_instr.comp, c_instr.jump);
            uint16_t comp_bit_val = get_comp_mnemonic_bit_value(c_instr.comp);
            uint16_t dest_bit_val = get_dest_mnemonic_bit_value(c_instr.dest);
            uint16_t jump_bit_val = get_jump_mnemonic_bit_value(c_instr.jump);
            printf("\ndest: %d, comp: %d, jump: %d", dest_bit_val, comp_bit_val, jump_bit_val);
            uint16_t binary_c_instruction = assemble_c(dest_bit_val, comp_bit_val, jump_bit_val);
            uint16_to_binary_string(binary_c_instruction, outputBuff);
            printf("\nbinary value: %s", outputBuff);
            fprintf(hackFile, "%s\n", outputBuff);
        }
    }

    if(feof(file)){
        printf("\nEOF\n");
    }else if (ferror(file)){
        perror("\nError occurred\n");
    }

    fclose(hackFile);
    fclose(file);
    return 0;
}

//gemini utility function
void uint16_to_binary_string(uint16_t value, char *output) {
    for (int i = 0; i < 16; i++) {
        // Check each bit from 15 down to 0
        if (value & (1 << (15 - i))) {
            output[i] = '1';
        } else {
            output[i] = '0';
        }
    }
    output[16] = '\0'; // Add the null terminator
}
