#include <generator.h>
#include <parser.h>
#include <lexer.h>
#include <codegen.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

//rm - means from memory(variable) to r8 LEGACY
instruction_t generate_mov_r8m(dynamic_array_t vars, register_8_bit_t reg, char* name){
	static uint8_t bytes[] = {
		0x8A, // opcode
		0b01000101, //modr/m
		0 //placeholder
	};
	
	//dynamic data
	instruction_t inst = (instruction_t){.bytes = malloc(3), .instruction_size = 3};
	memcpy(inst.bytes, bytes, 3);
	inst.bytes[1] |= reg << 3;
	inst.bytes[2] = define_stack_offset(vars, name);
	return inst;
}

//r64b - means immb to 64-bit register
instruction_t generate_mov_r64b(instruction_t* output, register_64_bit_t reg, uint8_t* value){
	static uint8_t bytes[] = {
		0x48, //switching into x64 mode
		0xB8, //opcode
		0,0,0,0,0,0,0,0 //placeholder for value
	};

	//static data
	instruction_t* inst = output;
	if(output == NULL) inst = &((instruction_t){.bytes = malloc(10), .instruction_size = 0});
	memcpy(&inst->bytes[inst->instruction_size], bytes, 2);

	//dynamic data
	inst->bytes[inst->instruction_size + 1] += reg;
	inst->instruction_size += 2;

	memcpy(&inst->bytes[inst->instruction_size], value, 8);
	inst->instruction_size += 8;
	return *inst;
}

//r64m means memory address to 64-bit register
instruction_t generate_lea_r64m(dynamic_array_t vars, instruction_t* output, register_64_bit_t reg, char* name, int offset){
	static uint8_t bytes[] = {
		0x48, //x64
		0x8D, //opcode
		0b1000101, //modr/m
		0 //placeholder
	};

	//static 
	instruction_t* inst = output;
	if(output == NULL) inst = &((instruction_t){.bytes = malloc(4), .instruction_size = 0});
	memcpy(&inst->bytes[inst->instruction_size], bytes, 3);

	//dynamic
	inst->instruction_size += 2;
	inst->bytes[inst->instruction_size] |= reg << 3;
	inst->bytes[inst->instruction_size + 1] = offset;
	if(offset == 0){
		inst->bytes[inst->instruction_size + 1] = define_stack_offset(vars, name);
	}
	inst->instruction_size += 2;
	
	return *inst;
}

instruction_t generate_syscall(instruction_t* output){
	static uint8_t bytes[] = {
		0x0F,
		0x05
	};

	instruction_t* inst = output;
	if(output == NULL) inst = &((instruction_t){.bytes = malloc(2), .instruction_size = 0});

	memcpy(inst->bytes + inst->instruction_size, bytes, 2);
	inst->instruction_size += 2;
	return *inst;
}

//r64r64 means from 64bit register to 64bit register
instruction_t generate_mov_r64r64(instruction_t* output,register_64_bit_t src, register_64_bit_t dest){
	static uint8_t bytes[3] = { 
		0x48, 
		0x89, //opcode
		0, //place holder for modrm
	};

	instruction_t* inst = output;
	if(output == NULL) inst = &((instruction_t){.bytes = malloc(3), .instruction_size = 0});

	memcpy(inst->bytes + inst->instruction_size, bytes, 3);
	inst->instruction_size += 3;
	inst->bytes[inst->instruction_size - 1] = (0b11000000 | (src << 3)) | dest;
	return *inst;
}

instruction_t generate_mov_r32r32(instruction_t* output,register_32_bit_t src, register_32_bit_t dest){
	static uint8_t bytes[3] = { 
		0x89, //opcode
		0, //place holder for modrm
	};

	instruction_t* inst = output;
	if(output == NULL) inst = &((instruction_t){.bytes = malloc(2), .instruction_size = 0});

	memcpy(inst->bytes + inst->instruction_size, bytes, 2);
	inst->instruction_size += 2;
	inst->bytes[inst->instruction_size - 1] = (0b11000000 | (src << 3)) | dest;
	return *inst;
}

instruction_t generate_mov_r32b(instruction_t* output, register_32_bit_t reg, uint8_t* value){
	//static data
	instruction_t* inst = output;
	if(output == NULL) inst = &((instruction_t){.bytes = malloc(5), .instruction_size = 0});

	//dynamic data
	inst->bytes[inst->instruction_size] = 0xB8 + reg;
	inst->instruction_size += 1;

	memcpy(&inst->bytes[inst->instruction_size], value, 4);
	inst->instruction_size += 4;
	return *inst;
}

instruction_t gen_add_to_eax32b(uint8_t* value){
	instruction_t inst = ((instruction_t){.bytes = malloc(5), .instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0x05;
	inst.instruction_size += 1;
	memcpy(inst.bytes + inst.instruction_size, value, 4);
	inst.instruction_size += 4;

	return inst;
}

instruction_t gen_sub_eax32b(uint8_t* value){
	instruction_t inst = ((instruction_t){.bytes = malloc(5), .instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0x2D;
	inst.instruction_size += 1;
	memcpy(inst.bytes + inst.instruction_size, value, 4);
	inst.instruction_size += 4;

	return inst;
}


instruction_t gen_sub_eax32m(uint8_t* offset){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1 + 4), .instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0x2B;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = 0x45;//0b10000101;
	inst.instruction_size += 1;
	
	inst.bytes[inst.instruction_size] = offset[0];
	inst.instruction_size += 1;
	
	return inst;
}

instruction_t gen_sub_eax32r32(register_32_bit_t reg){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1), .instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0x2B;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = 0b11000000 | reg;
	inst.instruction_size += 1; 
	return inst;
}

instruction_t gen_sub_r32r32(register_32_bit_t op1, register_32_bit_t op2){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1), .instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0x2B;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = (0b11000000 | op1 << 3) | op2;
	inst.instruction_size += 1; 
	return inst;
}

instruction_t gen_add_r32r32(register_32_bit_t op1, register_32_bit_t op2){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1), .instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0x01;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = (0b11000000 | op2 << 3) | op1;
	inst.instruction_size += 1; 
	return inst;
}
instruction_t gen_add_eax32m(uint8_t* offset){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1 + 4), .instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0x03;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = 0b01000101;
	inst.instruction_size += 1;
	inst.bytes[inst.instruction_size] = offset[0];
	inst.instruction_size += 1;
	
	return inst;
}

instruction_t gen_mul_r32(register_32_bit_t reg){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1), .instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0xF7;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = 0b11100000 | reg;
	inst.instruction_size += 1;
	
	return inst;
}

instruction_t gen_div_r32(register_32_bit_t reg){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1), .instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0xF7;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = 0b11110000 | reg;
	inst.instruction_size += 1;
	
	return inst;
}

instruction_t generate_mov_r32m(instruction_t* output, register_32_bit_t reg, uint8_t* offset){
	//static data
	instruction_t* inst = output;
	if(output == NULL) inst = &((instruction_t){.bytes = malloc(3), .instruction_size = 0});

	//dynamic data
	inst->bytes[inst->instruction_size] = 0x8B;
	inst->instruction_size += 1;

	inst->bytes[inst->instruction_size] = 0b01000101 | reg << 3;
	inst->instruction_size += 1;

	inst->bytes[inst->instruction_size] = offset[0];
	inst->instruction_size += 1;
	return *inst;
}

instruction_t gen_cmp_r32b(register_32_bit_t reg, uint8_t* value){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1 + 4), .instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0x81;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = 0b11111000 | reg;
	inst.instruction_size += 1;
	
	memcpy(inst.bytes + inst.instruction_size, value, 4);
	inst.instruction_size += 4;
	return inst;
}

instruction_t gen_jne(uint8_t offset){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1),.instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0x75;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = offset;
	inst.instruction_size += 1;
	return inst;
}

instruction_t gen_je(uint8_t offset){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1),.instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0x75;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = offset;
	inst.instruction_size += 1;
	return inst;
}

instruction_t gen_call(uint8_t* offset, int size){
	uint8_t value[] = {0,0,0,0};
	//value[0] = 'z';
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + size),.instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0xE8;
	inst.instruction_size += 1;

	memcpy(inst.bytes + inst.instruction_size, offset, size);
	inst.instruction_size += size;
	return inst;
}

instruction_t gen_js(uint8_t offset){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1),.instruction_size = 0});

	inst.bytes[inst.instruction_size] = 0x78;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = offset;
	inst.instruction_size += 1;
	return inst;
}

instruction_t gen_jns(uint8_t offset){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1),.instruction_size = 0});

	inst.bytes[inst.instruction_size] = 0x79;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = offset;
	inst.instruction_size += 1;
	return inst;
}

instruction_t gen_ret(){
	instruction_t inst = ((instruction_t){.bytes = malloc(1),.instruction_size = 0});

	inst.bytes[inst.instruction_size] = 0xC3;
	inst.instruction_size += 1;

	return inst;
}

instruction_t gen_add_r32b(register_32_bit_t reg, uint8_t* value){
	instruction_t inst = ((instruction_t){.bytes = malloc(1 + 1 + 4), .instruction_size = 0});
	inst.bytes[inst.instruction_size] = 0x81;
	inst.instruction_size += 1;

	inst.bytes[inst.instruction_size] = 0b11000000 | reg;
	inst.instruction_size += 1;
	
	memcpy(inst.bytes + inst.instruction_size, value, 4);
	inst.instruction_size += 4;
	return inst;
}