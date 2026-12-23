#include <asm.h>
#include <stdint.h>
#include "mnemonics.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <codegen.h>
#include <generator.h>

typedef struct{
    OPERATION op;
    register_32_bit_t reg;
    uint8_t value;
} opr_t;

instruction_t gen(opr_t op);    
OPERATION identify(char* str, int len);
register_32_bit_t identify_reg(char* str, int len);
uint8_t identify_byte(char* str, int len);

int8_t assembly(instruction_t* inst, char* str, int len){
    opr_t* oprs = malloc(sizeof(opr_t) * 256);
    opr_t* ptr = oprs;

    char* buff = malloc(len + 1);
    memcpy(buff + 1, str, len);
    buff[0] = ' ';

    for(int i = 0; i < len + 1; i++){
        if(buff[i - 1] == ' ' && buff[i - 1] == '\n'){
            ptr->op = identify(buff + i, 3);
            i += 4;
            ptr->reg = identify_reg(buff + i, 3);
            i += 4;
            ptr->value = identify_byte(buff + i, 3);
            i += 2;
            ptr += 1;
        }
    }

    for(int i = 0; i < ptr - oprs; i++){
        push_instruction(inst ,gen(oprs[i]));
    }
}

OPERATION identify(char* str, int len){
    typedef struct{
        char* n;
        OPERATION p;
    } pr;

    pr t[] = {
        (pr){.n = "mov", .p = MOV},
        (pr){.n = "sub", .p = SUB},
        (pr){.n = "add", .p = ADD},
    };


    for(int i = 0; i < sizeof(t) / sizeof(pr); i++){
        if(len == strlen(t[i].n) && memcmp(t[i].n, str, len) == 0){
            return t[i].p;
        }
    }
    return 0;
}

register_32_bit_t identify_reg(char* str, int len){
    typedef struct{
        char* n;
        register_32_bit_t p;
    } rg;

    rg t[] = {
        (rg){.n = "eax", .p = EAX},
        (rg){.n = "esp", .p = ESP},
        (rg){.n = "ebp", .p = EBP},
    };


    for(int i = 0; i < sizeof(t) / sizeof(rg); i++){
        if(len == strlen(t[i].n) && memcmp(t[i].n, str, len) == 0){
            return t[i].p;
        }
    }
    return 255;
}

uint8_t identify_byte(char* str, int len){
    return *(str + 2) - '0'; 
}

instruction_t gen(opr_t op){
    int8_t value[] = {0,0,0,0};
    value[0] = op.value;
    switch(op.op){
        case MOV: return generate_mov_r32b(NULL, op.reg, &value[0]);
        case ADD: return gen_add_r32b(op.reg, &value[0]);
    }
}