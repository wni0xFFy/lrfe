#include <stdint.h>
#include <coreutils.h>
#include <codegen.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

//check docs on https://en.wikipedia.org/wiki/Executable_and_Linkable_Format
const uint8_t BASE_ELF[] = {
    0x7f, 'E', 'L', 'F', 0x2, 0x1, 0x1, 0x3, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, //e_ident
    0x2,0x0,//e_type
    0x3E,0x0,//e_machine
    0x1,0x0,0x0,0x0,//e_version
    0x78, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, //e_entry(virtual address) 
    0x40,0x0,0x0,0x0,0x0,0x0,0x0,0x0, //header table offset e_phoff
    0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0, //e_shoff
    0x0,0x0,0x0,0x0, //e_flags
    0x40,0x0, //e_ehsize
    0x38,0x0, //e_phentsize
    0x1,0x0,//e_phnum
    0x40,0x0, //e_shentsize
    0x0,0x0, //e_shnum
    0x0,0x0, //e_shstrndx 64
    //PROGRAMM HEADER
    0x1,0x0,0x0,0x0,//p_type
    0x5,0x0,0x0,0x0,//p_flags
    0,0,0,0,0,0,0,0, //p_offset
    0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00,//p_vaddr
    0,0,0,0,0,0,0,0,//p_paddr
    0x78,0,0,0,0,0,0,0,//p_filesz 96
    0x78,0,0,0,0,0,0,0,//p_memsz 104
    0,0,0,0,0,0,0,0,//p_align
};

typedef struct{
    char* mark;
    uint8_t addr[4];
} tmp_addr;

void add_address(char* mark, uint8_t* addr, tmp_addr *addrs, int* count);
uint8_t* find_address(char* mark, tmp_addr *addrs, int count);
void convert_i32_i8(int i32, uint8_t* i8);
void convert_i8_i32(uint8_t* i8, int* i32);

dynamic_array_t create_elf_bytes(dynamic_array_t instructions){
    instruction_t* instrs = instructions.data;
    int executable_size = 0;
    for(int i = 0; i < instructions.size; i++) executable_size += instrs[i].instruction_size;

    uint8_t* output = malloc(120 + executable_size);
    uint8_t* output_save = output;
    memcpy(output, BASE_ELF, 120);
    output[96] += executable_size;
    output[104] += executable_size;
    output += 120;

    tmp_addr addrs[256] = {0};
    int count = 0;

    for(int i = 0; i < instructions.size; i++){
        if(instrs[i].mark != 0){
            if(instrs[i].instruction_size == 0){
                uint8_t val[4] = {0};
                int z = 0;
                convert_i32_i8(output - output_save + 0x400000, val);
                convert_i8_i32(val, &z);
                add_address(instrs[i].mark, &val[0], &addrs[0], &count);
               
                if(memcmp("main", instrs[i].mark, 4) == 0){
                    fprintf(stdout, "main addr : %x", z);
                    memcpy(output_save + 24, val, 4);
                }
            }
            else{
                uint8_t val[4] = {0};
                int addr = 0;
                convert_i8_i32(find_address(instrs[i].mark, addrs, count), &addr);
                addr -= output - output_save + 0x400000 + 4 + 1;
                convert_i32_i8(addr, val);
                memcpy(instrs[i].bytes + 1, val, 4);
                convert_i8_i32(instrs[i].bytes + 1, &addr);
            }   
        }   
        memcpy(output, instrs[i].bytes, instrs[i].instruction_size);
        output += instrs[i].instruction_size;
    }

    output -= executable_size + 120;
    return (dynamic_array_t){
        .data = output,
        .size = 120 + executable_size,
    };
}

uint8_t* find_address(char* mark, tmp_addr *addrs, int count){
    for(int i = 0; i < count; i++){
        if(strcmp(addrs[i].mark, mark)){
            return addrs[i].addr;
        }
    }
}

void add_address(char* mark, uint8_t* addr, tmp_addr *addrs, int* count){
    addrs[*count] = (tmp_addr){.mark = mark};
    memcpy(addrs[*count].addr,addr, 4);
    *count += 1;
}

void convert_i32_i8(int i32, uint8_t* i8){
    i8[3] = (i32 & 0xFF000000) >> 24;
    i8[2] = (i32 & 0x00FF0000) >> 16;
    i8[1] = (i32 & 0x0000FF00) >> 8;
    i8[0] = (i32 & 0x000000FF);
}

void convert_i8_i32(uint8_t* i8, int* i32){
    *i32 |= i8[3] << 24;
    *i32 |= i8[2] << 16;
    *i32 |= i8[1] << 8;
    *i32 |= i8[0] << 0;
}