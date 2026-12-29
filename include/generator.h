#pragma once
#include <coreutils.h>
#include <stdint.h>
#include <lexer.h>
#include <codegen.h>

typedef enum{
	AL,
	CL,
	DL,
	BL,
	AH,
	CH,
	DH,
	BH,
} register_8_bit_t;

typedef enum{
	AX,
	CX,
	DX,
	BX,
	SP,
	BP,
	SI,
	DI,
} register_16_bit_t;

typedef enum{
	EAX,
	ECX,
	EDX,
	EBX,
	ESP,
	EBP,
	ESI,
	EDI,
} register_32_bit_t;

typedef enum{
	RAX,
	RCX,
	RDX,
	RBX,
	RSP,
	RBP,
	RSI,
	RDI,
} register_64_bit_t;

typedef struct{
	char* name;
	int name_size;
	uint8_t address_offset; //offset relatively RBP
}  variable_t;

uint8_t str_to_num(char* str, int str_len);
uint8_t define_stack_offset(dynamic_array_t vars, char* name);
uint8_t push_instruction(dynamic_array_t* arr, instruction_t inst);
uint8_t push_variable(dynamic_array_t* arr, variable_t var);
int count_instructions(dynamic_array_t* insts);
	
instruction_t gen_sub_eax32b(uint8_t* value);
instruction_t gen_add_to_eax32b(uint8_t* value);
instruction_t gen_sub_eax32m(uint8_t* offset);
instruction_t gen_add_eax32m(uint8_t* offset);
instruction_t gen_add_r32b(register_32_bit_t reg, uint8_t* value);
instruction_t gen_sub_eax32r32(register_32_bit_t reg);
instruction_t gen_sub_r32r32(register_32_bit_t op1, register_32_bit_t op2);
instruction_t gen_add_r32r32(register_32_bit_t op1, register_32_bit_t op2);
instruction_t gen_mul_r32(register_32_bit_t reg);
instruction_t gen_div_r32(register_32_bit_t reg);

instruction_t generate_mov_r32b(instruction_t* output, register_32_bit_t reg, uint8_t* value);
instruction_t generate_mov_r32m(instruction_t* output, register_32_bit_t reg, uint8_t* offset);
instruction_t generate_mov_r32r32(instruction_t* output,register_32_bit_t src, register_32_bit_t dest);
instruction_t gen_cmp_r32b(register_32_bit_t reg, uint8_t* value);

instruction_t generate_mov_r8m(dynamic_array_t vars, register_8_bit_t reg, char* name);
instruction_t generate_mov_r64b(instruction_t* output, register_64_bit_t reg, uint8_t* value);
instruction_t generate_lea_r64m(dynamic_array_t vars, instruction_t* output, register_64_bit_t reg, char* name, int offset);
instruction_t generate_mov_r64r64(instruction_t* output,register_64_bit_t src, register_64_bit_t dest);

instruction_t generate_syscall(instruction_t* output);
instruction_t gen_jne(uint8_t offset);
instruction_t gen_je(uint8_t offset);
instruction_t gen_js(uint8_t offset);
instruction_t gen_jns(uint8_t offset);
instruction_t gen_ret();
instruction_t gen_call(uint8_t* offset, int size);