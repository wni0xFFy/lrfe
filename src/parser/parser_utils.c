#include "_internal_parser.h"
#include <parser.h>

operation_type tokentype_to_optype(token_type type){
	switch(type){
		case OPERATOR_PLUS: return ADD_OPT;
		case OPERATOR_MINUS: return SUB_OPT;	
		case OPERATOR_EQUAL: return EQUAL_OPT;
		case OPERATOR_DIV: return DIV_OPT;
		case OPERATOR_MUL: return MUL_OPT;
		default: return EQUAL_OPT;	
	}
}

int get_op_precedence(operation_type type){
	struct precedence_table{
		int precedence;
		operation_type type;
	};

	static const struct precedence_table table[] = {
		(struct precedence_table){.precedence = 0, .type = EQUAL_OPT},
		(struct precedence_table){.precedence = 1, .type = ADD_OPT},
		(struct precedence_table){.precedence = 1, .type = SUB_OPT},
		(struct precedence_table){.precedence = 2, .type = MUL_OPT},
		(struct precedence_table){.precedence = 2, .type = DIV_OPT},
	};
	for(int i = 0; i < sizeof(table) / sizeof(struct precedence_table); i++){
		if(type == table[i].type) return table[i].precedence;
	}
	return -1;
}