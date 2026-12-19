#pragma once
#include <coreutils.h>

//maybe add limits(like OPERATOR_GROUP_START)

typedef enum{
	OPERATORS_GROUP_START,

	OPERATOR_EQUAL,
	OPERATOR_FEWER,
	OPERATOR_GREATER,

	OPERATOR_PLUS,
	OPERATOR_MINUS,
	OPERATOR_MUL,
	OPERATOR_DIV,

	OPERATORS_GROUP_END,

	OPEN_CODE_BLOCK,
	CLOSE_CODE_BLOCK,
	
	NEWLINE,
	FUNCTION,
	NUM_LITERAL,
	VARIABLE,

	ASSIGN,
	COMMENT,
	
	KEYWORDS_GROUP_START,
	KEYWORD_WHILE,
	KEYWORD_VAR,
	KEYWORD_PRINT,
	KEYWORD_IF,
	KEYWORDS_GROUP_END,
	UNKNOWN,
} token_type;

typedef struct{
	token_type type; 
	char* str_view;
	int str_view_lenght;

	uint8_t value;
} token_t;

dynamic_array_t* tokens(char* input, unsigned long file_size);