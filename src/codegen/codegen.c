#include <coreutils.h>
#include <codegen.h>
#include <generator.h>
#include <lexer.h>
#include <parser.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

instruction_t generate_var_creation(dynamic_array_t* instructions, dynamic_array_t vars, node_t node, int offset);
void generate_if_prologue(dynamic_array_t* instructions, dynamic_array_t* vars, node_t node);
instruction_t generate_assignment(dynamic_array_t* instructions, dynamic_array_t* vars, node_t node);
instruction_t generate_print(dynamic_array_t* instructions, dynamic_array_t vars, node_t node);
void generate_while(dynamic_array_t* instructions, dynamic_array_t vars, node_t node);
uint8_t* generate_expression(dynamic_array_t* vars, dynamic_array_t* instructions, node_t node);

uint8_t _gen_node(dynamic_array_t* instructions, dynamic_array_t* vars, node_t node);
uint8_t gen_node(dynamic_array_t* instructions, dynamic_array_t* vars, node_t node){
	for(int i = 0; i < (node.childs.size); i++){
		fprintf(stdout, "hello");
		node_t _node = ((node_t*)node.childs.data)[i];
		if(_node.type == FN_NODE){
			fprintf(stdout, "badambum\n");
			fprintf(stdout, "%s\n", ((node_t*)_node.childs.data)[0].name);
			push_instruction(instructions, (instruction_t){.mark = ((node_t*)_node.childs.data)[0].name});
			if(memcmp(((node_t*)_node.childs.data)[0].name, "main", 4) == 0){
				generate_init(instructions);
			}
			_gen_node(instructions, vars, ((node_t*)_node.childs.data)[1]);

			if(memcmp(((node_t*)_node.childs.data)[0].name, "main", 4) != 0){
				push_instruction(instructions, gen_ret());		
			}
		}
	}
}
uint8_t _gen_node(dynamic_array_t* instructions, dynamic_array_t* vars, node_t node){
	instruction_t tmp_inst = {0};
	switch(node.type){
		case CODEBLOCK_NODE:
			for(int i = 0; i < node.childs.size; i++){
				_gen_node(instructions, vars, ((node_t*)node.childs.data)[i]);
				fprintf(stdout, "w");
			}
		break;
		case LET_NODE:
			tmp_inst = generate_var_creation(instructions,*vars, node, 0);
			push_instruction(instructions, tmp_inst);
			break;
		case WHILE_NODE:
			generate_while(instructions, *vars, node);
		break;
		case PRINT_NODE:
			tmp_inst = generate_print(instructions, *vars, node);
			push_instruction(instructions, tmp_inst);
			break;
		case IF_NODE:
		 	generate_if_prologue(instructions, vars, node);
			break;
		case ASSIGN_NODE:
			tmp_inst = generate_assignment(instructions, vars, node);
			push_instruction(instructions, tmp_inst);
			break;
		default:
			fprintf(stdout, "Node can't be compilated\n");
	}
	return tmp_inst.instruction_size;
}
//rewrite it into 32bit regs.
instruction_t generate_var_creation(dynamic_array_t* instructions, dynamic_array_t vars, node_t node, int offset){
	int8_t* command = malloc(10);
	command[0] = 0x89; 
	command[1] = 0b01000101; //mod r/m

	if(offset == 0){
		command[2] = define_stack_offset(vars, ((node_t*)node.childs.data)[0].name);
	}
	else{
		command[2] = offset;
	}
	generate_expression(&vars, instructions, ((node_t*)node.childs.data)[1]);
	return (instruction_t){.bytes = command, .instruction_size = 3};
}

void generate_if_prologue(dynamic_array_t* instructions, dynamic_array_t* vars, node_t node){
	uint8_t value[] = {0,0,0,0};
	generate_expression(vars, instructions, ((node_t*)node.childs.data)[0]);
	push_instruction(instructions, gen_cmp_r32b(EAX, &value[0]));

	switch(((node_t*)node.childs.data)[0].op){
		case EQUAL_OPT:
			push_instruction(instructions, gen_jne(255));
		break;

		case FEWER_OPT:
			push_instruction(instructions, gen_jns(255));
		break;

		case GREATER_OPT:
			push_instruction(instructions, gen_js(255));
		break;
		default:
		break;
	}

	int8_t* adrs = &((instruction_t*)instructions->data)[instructions->size - 1].bytes[1];

	int before = count_instructions(instructions);
	gen_node(instructions, vars, ((node_t*)node.childs.data)[1]);
	int size = count_instructions(instructions) - before;
	*adrs = size;
	/*s
		---'if' part should be like this--

		calculate_expression
		cmp eax, 0 # 0x38 0b11100000 

		jne brk
		--PART WITH CHILD NODES--
		brk:
	*/
}

instruction_t generate_print(dynamic_array_t* instructions,dynamic_array_t vars, node_t node){
	instruction_t inst = {
		.bytes = malloc(256),
		.instruction_size = 0
	};
	int offset = ((variable_t*)vars.data)[vars.size - 1].address_offset - 16;

	if(((node_t*)node.childs.data)[0].type == IDENTIFIER){
		offset = define_stack_offset(vars, ((node_t*)node.childs.data)[0].name);
	}
	else{
		((node_t*)node.childs.data)[1] = ((node_t*)node.childs.data)[0];
		instruction_t instr = generate_var_creation(instructions,vars, node, offset);
		memcpy(inst.bytes, instr.bytes, instr.instruction_size);
		inst.instruction_size += instr.instruction_size;
	}

	uint8_t syscall_num[] = {0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
	uint8_t output[] =      {0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
	uint8_t lenght[] =      {0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
	generate_mov_r64b(&inst, RDI, &syscall_num[0]);
	generate_mov_r64b(&inst, RAX, &output[0]);
	generate_mov_r64b(&inst, RDX, &lenght[0]);
	
	generate_lea_r64m(vars, &inst, RSI, " ", offset);
	generate_syscall(&inst);

	return inst;
}

uint8_t generate_init(dynamic_array_t* instructions){
	push_instruction(instructions, generate_mov_r64r64(NULL, RSP, RBP));
	return 0;
}

uint8_t generate_exit(dynamic_array_t* instructions){
	static uint8_t syscall_num[] = {0x3C, 0,0,0,0,0,0,0};
	static uint8_t retcode[] = {0,0,0,0,0,0,0,0};
	push_instruction(instructions,generate_mov_r64b(NULL, RAX, &syscall_num[0]));
	push_instruction(instructions,generate_mov_r64b(NULL, RDI, &retcode[0]));
	push_instruction(instructions,generate_syscall(NULL));
	return 0;
}

void generate_while(dynamic_array_t* instructions, dynamic_array_t vars, node_t node){
	uint8_t value[] = {0,0,0,0};
	generate_expression(&vars, instructions, ((node_t*)node.childs.data)[0]);
	push_instruction(instructions, gen_cmp_r32b(EAX, &value[0]));

	switch(((node_t*)node.childs.data)[0].op){
		case EQUAL_OPT: push_instruction(instructions, gen_jne(255)); break;
		case FEWER_OPT: push_instruction(instructions, gen_jns(255)); break;
		case GREATER_OPT: push_instruction(instructions, gen_js(255)); break;
		default: break;
	}
	int8_t* skip = &((instruction_t*)instructions->data)[instructions->size - 1].bytes[1];

	int before = count_instructions(instructions);
	gen_node(instructions, &vars, ((node_t*)node.childs.data)[1]);

	generate_expression(&vars, instructions, ((node_t*)node.childs.data)[0]);
	push_instruction(instructions, gen_cmp_r32b(EAX, &value[0]));

	switch(((node_t*)node.childs.data)[0].op){
		case EQUAL_OPT: push_instruction(instructions, gen_je(255)); break;
		case FEWER_OPT: push_instruction(instructions, gen_js(255)); break;
		case GREATER_OPT: push_instruction(instructions, gen_jns(255)); break;
		default: break;
	}

	int8_t* start = &((instruction_t*)instructions->data)[instructions->size - 1].bytes[1];

	int size = count_instructions(instructions) - before;
	*skip = size;
	*start = size * -1;
}

instruction_t generate_assignment(dynamic_array_t* instructions, dynamic_array_t* vars, node_t node){
	int8_t* command = malloc(10);
	command[0] = 0x89; 
	command[1] = 0b01000101; //mod r/m
	command[2] = define_stack_offset(*vars, ((node_t*)node.childs.data)[0].name);
	generate_expression(vars, instructions, ((node_t*)node.childs.data)[1]);
	return (instruction_t){.bytes = command, .instruction_size = 3};
}

uint8_t* generate_expression(dynamic_array_t* vars, dynamic_array_t* instructions, node_t node){
	uint8_t value[] = {
		0, 0, 0, 0,
	};

	if(node.type != BINARY_OPERATION){
		if(node.type == IDENTIFIER){
			value[0] = define_stack_offset(*vars, node.name);
			push_instruction(instructions, generate_mov_r32m(NULL, EAX, &value[0]));
		}
		if(node.type == FN_CALL_NODE){
			fprintf(stderr, "%s ", node.name);
			push_instruction(instructions, gen_call(node.name, strlen(node.name)));
		}
		else{
			value[0] = node.value;
			push_instruction(instructions, generate_mov_r32b(NULL, EAX, &value[0]));
		}
		return NULL;
	}

	switch(node.op){
		case MUL_OPT:
			generate_expression(vars, instructions, ((node_t*)node.childs.data)[0]);
			push_instruction(instructions, generate_mov_r32r32(NULL, EAX, ECX));
			generate_expression(vars, instructions, ((node_t*)node.childs.data)[1]);
			push_instruction(instructions, gen_mul_r32(ECX));
		break;
		case DIV_OPT:
			generate_expression(vars, instructions, ((node_t*)node.childs.data)[1]);
			push_instruction(instructions, generate_mov_r32r32(NULL, EAX, ECX));
			generate_expression(vars, instructions, ((node_t*)node.childs.data)[0]);
			push_instruction(instructions, gen_div_r32(ECX));
		break;
		case ADD_OPT:
			switch(((node_t*)node.childs.data)[1].type){
				case IDENTIFIER: 
				    generate_expression(vars, instructions, ((node_t*)node.childs.data)[0]);
					value[0] = define_stack_offset(*vars, ((node_t*)node.childs.data)[1].name);
					push_instruction(instructions, gen_add_eax32m(&value[0]));
				break;
				case VALUE:
					generate_expression(vars, instructions, ((node_t*)node.childs.data)[0]);
					value[0] = ((node_t*)node.childs.data)[1].value;
					push_instruction(instructions, gen_add_to_eax32b(&value[0]));
				break;	
				case BINARY_OPERATION:
					generate_expression(vars, instructions, ((node_t*)node.childs.data)[1]);
					push_instruction(instructions, generate_mov_r32r32(NULL, EAX, ECX));
					generate_expression(vars, instructions, ((node_t*)node.childs.data)[0]);
					push_instruction(instructions, gen_add_r32r32(EAX, ECX));
				break;
			}
		break;
		case SUB_OPT:
			switch(((node_t*)node.childs.data)[1].type){
				case IDENTIFIER: 
					generate_expression(vars, instructions, ((node_t*)node.childs.data)[0]);
					value[0] = define_stack_offset(*vars, ((node_t*)node.childs.data)[1].name);
					push_instruction(instructions, gen_sub_eax32m(&value[0]));
				break;
				case VALUE:
					generate_expression(vars, instructions, ((node_t*)node.childs.data)[0]);
					value[0] = ((node_t*)node.childs.data)[1].value;
					push_instruction(instructions, gen_sub_eax32b(&value[0]));
				break;	
				case BINARY_OPERATION:
					generate_expression(vars, instructions, ((node_t*)node.childs.data)[1]);
					push_instruction(instructions, generate_mov_r32r32(NULL, EAX, ECX));
					generate_expression(vars, instructions, ((node_t*)node.childs.data)[0]);
					push_instruction(instructions, gen_sub_r32r32(EAX, ECX));
				break;
			}
		break;
 
		case GREATER_OPT:
		case FEWER_OPT:
		case EQUAL_OPT:
			generate_expression(vars, instructions, ((node_t*)node.childs.data)[1]);
			push_instruction(instructions, generate_mov_r32r32(NULL, EAX, ECX));
			generate_expression(vars, instructions, ((node_t*)node.childs.data)[0]);
			push_instruction(instructions, gen_sub_eax32r32(ECX));

			/* this stuff is cool, but i'll do it later */
			// value[0] = 0;
			// push_instruction(instructions, gen_cmp_r32b(EAX, &value[0]));
			// value[0] = 1;
			// push_instruction(instructions, generate_mov_r32b(NULL, EAX, &value[0]));
			// push_instruction(instructions, gen_jne(5));
			// value[0] = 0;
			// push_instruction(instructions, generate_mov_r32b(NULL, EAX, &value[0]));
			break;
		default:
			fprintf(stdout, "unknown op\n");
	}
	return NULL;
} 