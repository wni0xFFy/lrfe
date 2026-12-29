#include <lexer.h>

char* token_to_string(int token){
    char* text_impl[] = { 
		"gs",
		"EQUAL",
		"FEWER",
		"GREATER",
		"PLUS",
	    "MINUS",
		"MUL",
		"DIVIDE",
		"ge",
		"OPEN-BRACKET-FIGURE",
		"CLOSE-BRACKET-FIGURE",
		"OPEN-BRACKET",
		"CLOSE-BRACKET",
		"NEWLINE\n",
		"FUNCTION",
		"NUM-LITERAL",
		"VARIABLE",
		"STRING",
		"ASSIGN",
		"COMMENT",
		"gs",	
		"WHILE",
		"LET",
		"PRINT",
		"FN",
		"IF",
		"ASM",
		"ge",
		"UNKNOWN",
	};	
    return text_impl[token];
}