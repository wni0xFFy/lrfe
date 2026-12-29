#pragma once

#include <lexer.h>

typedef enum node_type{
	LET_NODE = 1,
	IF_NODE,
	PRINT_NODE,
	WHILE_NODE,
	ASSIGN_NODE,
	FN_NODE,
	FN_CALL_NODE,
	BINARY_OPERATION,
	VALUE,
	IDENTIFIER,
	CODEBLOCK_NODE,
	UNDEFINED_NODE,
} node_type;

typedef enum{
	EQUAL_OPT,
	FEWER_OPT,
	GREATER_OPT,
	ADD_OPT,
	SUB_OPT,
	MUL_OPT,
	DIV_OPT,
} operation_type;

typedef struct attributes{
	uint8_t closed;
} attributes;

typedef struct node_t{
	dynamic_array_t childs;

	attributes attr; //attributes also contains flags
	node_type type;
	operation_type op;
	char error_msg[256];
	int value;
	char name[256];

	unsigned long line;
	
	uint64_t magic;
} node_t;

node_t nodes(dynamic_array_t* tokens, dynamic_array_t* errors);
const char* nodetype_string(node_type type);
void print_tree(node_t root, int tab);