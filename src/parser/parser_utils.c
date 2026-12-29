#include "_internal_parser.h"
#include <parser.h>
#include <stdio.h>

operation_type tokentype_to_optype(token_type type){
	switch(type){
		case OPERATOR_PLUS: return ADD_OPT;
		case OPERATOR_MINUS: return SUB_OPT;	
		case OPERATOR_FEWER: return FEWER_OPT;
		case OPERATOR_GREATER: return GREATER_OPT;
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
		(struct precedence_table){.precedence = 0, .type = FEWER_OPT},
		(struct precedence_table){.precedence = 0, .type = GREATER_OPT},
		(struct precedence_table){.precedence = 1, .type = ADD_OPT},
		(struct precedence_table){.precedence = 1, .type = SUB_OPT},
		(struct precedence_table){.precedence = 2, .type = MUL_OPT},
		(struct precedence_table){.precedence = 2, .type = DIV_OPT},
	};
	for(unsigned long i = 0; i < sizeof(table) / sizeof(struct precedence_table); i++){
		if(type == table[i].type) return table[i].precedence;
	}
	return -1;
}

const char* nodetype_string(node_type type){
	typedef struct t{
		const char* s;
		node_type t;
	} t;

	static const t tbl[] = {
		(t){.s = "let", .t = LET_NODE},
		(t){.s = "if", .t = IF_NODE},
		(t){.s = "print", .t = PRINT_NODE},
		(t){.s = "binop", .t = BINARY_OPERATION},
		(t){.s = "val", .t = VALUE},
		(t){.s = "identifier", .t = IDENTIFIER},
		(t){.s = "codeblock", .t = CODEBLOCK_NODE},
		(t){.s = "while", .t = WHILE_NODE},
		(t){.s = "fn", .t = FN_NODE},
		(t){.s = "call fn", .t = FN_CALL_NODE},
		(t){.s = "assignment", .t = ASSIGN_NODE},
		(t){.s = "und", .t = UNDEFINED_NODE},
	};

	for(unsigned long i = 0; i < sizeof(tbl) / sizeof(t); i++){
		if(type == tbl[i].t) return tbl[i].s;
	}
	return "sorry..";
}

void print_tree(node_t root, int tab){
	fprintf(stdout, "\n");
	for(int i = 0; i < tab; i++) fprintf(stdout, "\t");
	fprintf(stdout, "|Type : %s | Value : %d | Magic : %d | Error : %s |", nodetype_string(root.type), (int)root.value, (int)root.magic, root.error_msg);
	if(root.type == IDENTIFIER) fprintf(stdout, "Name : %s|", root.name);
	for(int i = 0; i < root.childs.size; i++) print_tree(((node_t*)root.childs.data)[i], tab + 1);
}

 void append_node(dynamic_array_t* arr, node_t node){
	if(check_array_capacity(arr, sizeof(node_t)) != 0) return;
	node_t* nds = arr->data;
	nds[arr->size] = node;
	arr->size += 1;
}

int give_magic(node_t* root, int magic){
	root->magic = magic;
	magic += 1;
	for(int i = 0; i < root->childs.size; i++){
		magic = give_magic(&((node_t*)root->childs.data)[i], magic);
	}
	return magic;
}