#pragma once
#include <coreutils.h>

//maybe add limits(like OPERATOR_GROUP_START)

typedef enum{
	OPERATORS_GROUP_START = -1,

	OPERATOR_EQUAL = 0,
	OPERATOR_FEWER = 0,
	OPERATOR_GREATER = 0,

	OPERATOR_PLUS = 1,
	OPERATOR_MINUS = 1,
	OPERATOR_MUL = 2,
	OPERATOR_DIV = 2,

	OPERATORS_GROUP_END = 3,
	//add fewer and greater

	OPEN_CODE_BLOCK,
	CLOSE_CODE_BLOCK,
	
	NEWLINE,
	FUNCTION,
	NUM_LITERAL,
	VARIABLE,

	KEYWORDS_GROUP_START,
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