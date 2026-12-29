#pragma once
#include <coreutils.h>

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
	OPEN_BRACKET,
	CLOSE_BRACKET,
	
	NEWLINE,
	FUNCTION,
	NUM_LITERAL,
	VARIABLE,
	STRING,

	ASSIGN,
	COMMENT,
	
	KEYWORDS_GROUP_START,
	KEYWORD_WHILE,
	KEYWORD_VAR,
	KEYWORD_PRINT,
	KEYWORD_FN,
	KEYWORD_IF,
	KEYWORD_ASM,
	KEYWORDS_GROUP_END,
	UNKNOWN,
} token_type;

typedef struct{
	token_type type; 
	char* str_view;
	int str_view_lenght;

	unsigned long line;
	int8_t value;
} token_t;

dynamic_array_t* tokens(char* input, unsigned long file_size);