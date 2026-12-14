#include <parser.h>
#include <stdio.h>
#include <coreutils.h>
#include <stdlib.h>
#include <string.h>
#include "_internal_parser.h"

node_t parse_let(token_t* tokens, int* current_pos, int tokens_size);
node_t build_node(token_t* tokens, int* current_pos, int tokens_size);
node_t parse_if(token_t* tokens, int* current_pos, int tokens_size);
node_t parse_print(token_t* tokens, int* current_pos, int tokens_size);

void print_tree(node_t root, int tab);
void append_node(dynamic_array_t* arr, node_t node);

node_t nodes(dynamic_array_t* tokens){
	int current_pos = 0;
	node_t root = build_node(tokens->data, &current_pos, tokens->size);
	if(root.error_msg[0] != 0){
		fprintf(stdout, "err : %s", root.error_msg);
	}
	print_tree(root, 0);
	return root;
}



node_t assembly_expression(token_t* tokens, int* current_pos, int tokens_size){
	if(tokens[*current_pos].type == NEWLINE){
		return (node_t){
			.attr = {0},
			.type = BINARY_OPERATION,
			.value = 243,
			.error_msg = "empty expr!"
		};
	}
	
	for(int i = *current_pos; i < tokens_size; i++){
		if(tokens[i].type == OPEN_CODE_BLOCK || tokens[i].type == NEWLINE || tokens[i].type == CLOSE_CODE_BLOCK){
			tokens_size = i;
			fprintf(stdout, "chgnt");
			break;
		}
	}
	
	uint8_t last_op = 255;
	int last_op_index = 0;
	int start_pos = *current_pos;

	node_t node = (node_t){
		.attr = {0},
		.childs = create_array(2, sizeof(node_t)),
		.type = BINARY_OPERATION,
		.value = 242,
	};

	//find the least worth operation
	for(int i = *current_pos; i < tokens_size; i += 1){
		if(tokens[i].type > OPERATORS_GROUP_START && tokens[i].type < OPERATORS_GROUP_END){
			operation_type type = tokentype_to_optype(tokens[i].type);
			int prec = get_op_precedence(type);
			if(prec < last_op){
				last_op = prec;
				last_op_index = i;
				node.op = type;
			}
		}

		
	}

	*current_pos = tokens_size - 1;
	//if we have no op it means that block is value
	if(last_op == 255){
		node.value = tokens[*current_pos].value;
		node.type = VALUE;
		return node;
	}

	node_t left = assembly_expression(tokens, &start_pos, last_op_index);
	last_op_index += 1;
	node_t right = assembly_expression(tokens, &last_op_index, tokens_size);

	((node_t*)node.childs.data)[0] = left;
	((node_t*)node.childs.data)[1] = right;
	node.childs.size = 2;

	return node;
}

node_t build_node(token_t* tokens, int* current_pos, int tokens_size){
	node_t node = {0};
	switch(tokens[*current_pos].type){ 
		case KEYWORD_IF:
			node = parse_if(tokens, current_pos, tokens_size);
			return node;
		case KEYWORD_VAR:
			node = parse_let(tokens, current_pos, tokens_size);
			return node;
		case KEYWORD_PRINT:
			node = parse_print(tokens, current_pos, tokens_size);
			return node;
		case OPEN_CODE_BLOCK:
			*current_pos += 1;
			if(tokens[*current_pos].type == NEWLINE) *current_pos += 1;
			node_t ret = (node_t){
				.type = CODEBLOCK_NODE,
				.value = 16,
				.childs = create_array(2, sizeof(node_t))
			};
			node_t n = {0};
			while(tokens[*current_pos].type != CLOSE_CODE_BLOCK){
				if(*current_pos >= tokens_size){
					fprintf(stdout, "unclosed bracket");
					break;
				}
				fprintf(stdout, "\nkid on %d with max %d\n", *current_pos, tokens_size);
				n = build_node(tokens, current_pos, tokens_size);
				*current_pos += 1;
				if(n.type != UNKNOWN) append_node(&ret.childs, n);
			}
			return ret;
		
		case NUM_LITERAL:
			node = assembly_expression(tokens, current_pos, tokens_size);
			*current_pos += 1;
			return node;
		case NEWLINE:
			node.type = UNKNOWN;
			return node;
		default:
			fprintf(stdout, "Node can't be compilated!, %d", tokens[*current_pos].type);
			node.type = UNKNOWN;
			return node;
	}
}

node_t parse_if(token_t* tokens, int* current_pos, int tokens_size){
	node_t node = (node_t){
		.attr = {0},
		.childs = create_array(2, sizeof(node_t)),
		.type = IF_NODE,
		.value = 0,
	};
	*current_pos += 1;
	((node_t*)node.childs.data)[0] = assembly_expression(tokens, current_pos, tokens_size);
	if(((node_t*)node.childs.data)[0].error_msg[0] != 0){
		fprintf(stdout, "err : %s", ((node_t*)node.childs.data)[0].error_msg);
	}
	*current_pos += 1;
	if(tokens[*current_pos].type == OPEN_CODE_BLOCK) fprintf(stdout, "opn");
	((node_t*)node.childs.data)[1] = build_node(tokens, current_pos, tokens_size);
	node.childs.size += 2;
	return node;
}

node_t parse_print(token_t* tokens, int* current_pos, int tokens_size){
	node_t node = (node_t){
		.childs = create_array(1, sizeof(node_t)),
		.type = PRINT_NODE,
		.value = 45,
	};

	*current_pos += 1;
	((node_t*)node.childs.data)[0] = assembly_expression(tokens, current_pos, tokens_size);
	strcpy(node.error_msg, ((node_t*)node.childs.data)[0].error_msg);
	node.childs.size = 1;

	return node;
}

node_t parse_let(token_t* tokens, int* current_pos, int tokens_size){
	node_t node = (node_t){
		.childs = create_array(2, sizeof(node_t)),
		.type = LET_NODE,
		.value = 149,
		.error_msg = {0},
	};

	*current_pos += 2;
	if(tokens[*current_pos].type != ASSIGN){
		fprintf(stdout, "f %d", tokens[*current_pos].type);
		strcpy(node.error_msg, "Expected '=' ");
		return node;
	}
	((node_t*)node.childs.data)[0] = (node_t){
		.type = IDENTIFIER,
		.value = 0,
	};
	*current_pos += 1;
    
	((node_t*)node.childs.data)[0] = assembly_expression(tokens, current_pos, tokens_size);	
	strcpy(node.error_msg, ((node_t*)node.childs.data)[0].error_msg);
	node.childs.size = 2;
	return node;
}
void print_tree(node_t root, int tab){
	fprintf(stdout, "\n");
	for(int i = 0; i < tab; i++) fprintf(stdout, "\t");
	fprintf(stdout, "type : %d value : %d", root.type, root.value);
	for(int i = 0; i < root.childs.size; i++) print_tree(((node_t*)root.childs.data)[i], tab + 1);
}

 void append_node(dynamic_array_t* arr, node_t node){
	if(check_array_capacity(arr, sizeof(node_t)) != 0) return;
	
	node_t* nds = arr->data;
	nds[arr->size] = node;
	arr->size += 1;
}