#pragma once

#include <lexer.h>

//struct node_t;
// typedef struct node_t{
// 	token_t token;
// 	token_t* args;
// 	int args_count;

// 	int child_count;
// 	struct node_t* child;

// 	uint8_t flags;
// } node_t;


typedef enum node_type{
	LET_NODE = 1,
	IF_NODE,
	PRINT_NODE,
	BINARY_OPERATION,
	VALUE,
	IDENTIFIER,
	CODEBLOCK_NODE,
	UNDEFINED_NODE,
} node_type;

typedef enum{
	EQUAL_OPT,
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
	uint8_t value;
} node_t;

node_t nodes(dynamic_array_t* tokens); 