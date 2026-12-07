#include <parser.h>
#include <stdio.h>
#include <coreutils.h>
#include <stdlib.h>
#include "_internal_parser.h"

node_t build_node(token_t* tokens, int* current_pos, int tokens_size);
node_t parse_if(token_t* tokens, int* current_pos, int tokens_size);

node_t nodes(dynamic_array_t* tokens){
	node_t root = {
		.attr = {0},
		.type = CODEBLOCK_NODE,
		.childs = create_array(16, sizeof(node_t)),
	};

	int current_pos = 0;

	build_node(tokens->data, &current_pos, tokens->size);
	return root;
	node_t n = assembly_expression(tokens->data, &current_pos, tokens->size);

	fprintf(stdout, "chlds : %d\n op : %d\n\n", n.childs.size, n.op);
	fprintf(stdout, "chlds_r : %d\n op : %d\n\n", ((node_t*)n.childs.data)[1].childs.size, ((node_t*)n.childs.data)[1].op);
	fprintf(stdout, "chlds_l : %d\n op : %d\n\n", ((node_t*)n.childs.data)[0].childs.size, ((node_t*)n.childs.data)[0].op);
	token_t* tks = tokens->data;

	for(int i = 0; i < tokens->size; i++){
		fprintf(stdout, "%d : %d\n", i, tks[i].value);
	}
	
	return root;
}



node_t assembly_expression(token_t* tokens, int* current_pos, int tokens_size){
	for(int i = 0; i < tokens_size; i++){
		if(tokens[i].type == OPEN_CODE_BLOCK){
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

		*current_pos += 1;
	}

	//if we have no op it means that block is value
	if(last_op == 255){
		node.value = tokens[*current_pos].value;
		//fprintf(stdout, "booo\n");
		//fprintf(stdout, "val : %d on indx : %d\n", node.value, *current_pos);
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
	switch(tokens[*current_pos].type){
		case KEYWORD_IF:
			node_t node = parse_if(tokens, current_pos, tokens_size);
			return node;
		case OPEN_CODE_BLOCK:
			while(tokens[*current_pos].type != CLOSE_CODE_BLOCK){
				node_t n = build_node(tokens, current_pos, tokens_size);
			}
			break;
		default:
			fprintf(stdout, "Node can't be compilated!");
			*current_pos += 1;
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
	((node_t*)node.childs.data)[1] = build_node(tokens, current_pos, tokens_size);
	if(tokens[*current_pos].type == OPEN_CODE_BLOCK) fprintf(stdout, "opn");
}