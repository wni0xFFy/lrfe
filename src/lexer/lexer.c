#include <lexer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <coreutils.h>
#include <ctype.h>
#include <stdint.h>

token_type identify_token_type(token_t* tok, char* str, unsigned long len, unsigned long* pos, int limit);
int8_t is_token_end(char ch);
uint8_t push_token(dynamic_array_t* arr, token_type type, char* token_str, int token_lenght, uint8_t value, unsigned long line);
void ffsymbol(char** str, unsigned int* len);
int search_not_ch(char* input, char* chars);

typedef struct{
	token_type type;
	int16_t value;
	int8_t retcode;
} type_return;

type_return is_legal_identifier(char* str, unsigned long len);
type_return is_int(char* str, unsigned long len);
type_return is_char(char* str, unsigned long len);

dynamic_array_t* tokens(char* input, unsigned long file_size){
	dynamic_array_t* arr = malloc(sizeof(dynamic_array_t));
	*arr = create_array(16, sizeof(token_t));

	int line = 1;

	ffsymbol(&input, (unsigned int*)&file_size);

	char* last_token_start = input;
	
	for(unsigned long i = 0; i < file_size; i++){
		if(is_token_end(input[i])){
			token_t tok = {0};
			token_t sep_token = {0};

			token_type tk = identify_token_type(&tok, last_token_start, (input + i) - last_token_start, &i, (int)file_size);
			push_token(arr, tk, last_token_start, (input + i) - last_token_start, tok.value, line);

			int separator_len = search_not_ch(input + i, " \n");
			if(separator_len > 0){
				token_type s_tk = identify_token_type(&sep_token, input + i, separator_len, &i, (int)file_size);
				if(s_tk != UNKNOWN){
					i += separator_len;
					push_token(arr, s_tk, input + 1, separator_len, sep_token.value, line);
				}
			}
			
			while(i < file_size && (input[i] == '\n' || input[i] == ' ')){
				if(input[i] == '\n') line++;
				i++;
			}
			
			last_token_start = input + i;
		}
	}

	return arr;
}


token_type identify_token_type(token_t* tok, char* str, unsigned long len, unsigned long* pos, int limit){
	struct table{
		char* str;
		token_type tp;
	};

	const static struct table tokens_table[] = {
		(struct table){.str = "let", .tp = KEYWORD_VAR},
		(struct table){.str = "print", .tp = KEYWORD_PRINT},
		(struct table){.str = "while", .tp = KEYWORD_WHILE},
		(struct table){.str = "fn", .tp = KEYWORD_FN},
		(struct table){.str = "if", .tp = KEYWORD_IF}, 
		(struct table){.str = "_asm_", .tp = KEYWORD_ASM},
		(struct table){.str = "}", .tp = CLOSE_CODE_BLOCK},
		(struct table){.str = "{", .tp = OPEN_CODE_BLOCK},
		(struct table){.str = ")", .tp = CLOSE_BRACKET},
		(struct table){.str = "(", .tp = OPEN_BRACKET},
		(struct table){.str = "+", .tp = OPERATOR_PLUS},
		(struct table){.str = "-", .tp = OPERATOR_MINUS},
		(struct table){.str = "*", .tp = OPERATOR_MUL},
		(struct table){.str = "/", .tp = OPERATOR_DIV},
		(struct table){.str = "<", .tp = OPERATOR_FEWER},
		(struct table){.str = ">", .tp = OPERATOR_GREATER},
		(struct table){.str = "==", .tp = OPERATOR_EQUAL},
		(struct table){.str = "=", .tp = ASSIGN},
		(struct table){.str = "#", .tp = COMMENT},	
		(struct table){.str = ";", .tp = NEWLINE},
	};

	for(unsigned long i = 0; i < sizeof(tokens_table) / sizeof(struct table); i++){
		if(strlen(tokens_table[i].str) == len + 1 && len + 1 < limit){
			if(memcmp(str, tokens_table[i].str, strlen(tokens_table[i].str)) == 0){
				*pos += 1;
				return tokens_table[i].tp;
			}
		}

		if(strlen(tokens_table[i].str) != len) continue;
		if(memcmp(str, tokens_table[i].str, strlen(tokens_table[i].str)) == 0){
			return tokens_table[i].tp;
		}
	}

	type_return (*checkers[])(char*, unsigned long) = {
		is_int, 
		is_legal_identifier,
		is_char,
	};

	for(int i = 0; i < sizeof(checkers) / sizeof(checkers[0]); i++){
		type_return r = checkers[i](str, len);
		if(r.retcode > -1){
			tok->value = r.value;
			return r.type;
		}
	}

	return UNKNOWN;
}

type_return is_legal_identifier(char* str, unsigned long len){
	for(int i = 0; i < len; i++){
		if(str[i] < 'a' || str[i] > 'z') return (type_return){.type = UNKNOWN, .retcode = -1, .value = 0};
	}
	return (type_return){.type = VARIABLE, .retcode = 0, .value = 0};
}

type_return is_int(char* str, unsigned long len){
	uint8_t num = 0;
	int digit = 0;
	for(unsigned long idx = 0; idx < len; idx++){
		digit = isdigit(str[idx]);
		if(digit == 0 && str[idx] != '0') return (type_return){.type = UNKNOWN, .retcode = -1, .value = 0};
		else num *=	10; num += str[idx] - '0';
	}
	return (type_return){.type = NUM_LITERAL, .retcode = 0, .value = num};
}

type_return is_char(char* str, unsigned long len){
	if(str[0] == '\'' && str[len - 1] == '\'') return (type_return){.type = NUM_LITERAL, .retcode = 0, .value = str[1]};
	return (type_return){.type = UNKNOWN, .retcode = -1, .value = 0};
}


// Utils
uint8_t push_token(dynamic_array_t* arr, token_type type, char* token_str, int token_lenght, uint8_t value, unsigned long line){
	if(check_array_capacity(arr, sizeof(token_t))) return 1; 
	((token_t*)arr->data)[arr->size] = (token_t){
		.value = value,
		.type = type, 
		.str_view = token_str, 
		.line = line,
		.str_view_lenght = token_lenght,
	};
	arr->size += 1;
	return 0;
}

void ffsymbol(char** str, unsigned int* len){
	char* end = *str + *len;
	while(*str < end && (**str == '\n' || **str == ' ')){
		*str += 1; 
		*len -= 1;
	}
}

int8_t is_token_end(char ch){
	char ends[] = " \n;=+-*/{}()";
	for(int i = 0; i < sizeof(ends); i++){
		if(ch == ends[i]) return 1;
	}
	return 0;
}

int search_not_ch(char* input, char* chars){
	for(int i = 1; i < strlen(input); i++){
		int err = 0;
		for(int j = 0; j < strlen(chars); j++){
			if(input[i] != chars[j]) err++;
		}
		if(err == strlen(chars)) return i;
	}
    return -1;
}