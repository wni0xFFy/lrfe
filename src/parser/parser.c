#include <parser.h>
#include <stdio.h>
#include <coreutils.h>
#include <stdlib.h>


node_t token_node_type(node_t* inode, token_t token);
node_t assembly_expression(token_t* tokens, int* current_pos, int tokens_size);
node_t assembly_node(token_t* tokens, int* current_pos, int tokens_size);
inline int is_keyword(token_t tk);

node_t nodes(dynamic_array_t* tokens){
	node_t root = {
		.attr = {0},
		.type = CODEBLOCK_NODE,
		.childs = create_array(16, sizeof(node_t)),
	};
	int current_pos = 0;
	node_t n = assembly_expression(tokens->data, &current_pos, tokens->size);

	fprintf(stdout, "chlds : %d\n", n.childs.size);
	fprintf(stdout, "chlds_r : %d\n", ((node_t*)n.childs.data)[1].childs.size);
	fprintf(stdout, "chlds_l : %d\n", ((node_t*)n.childs.data)[0].childs.size);
	token_t* tks = tokens->data;

	for(int i = 0; i < tokens->size; i++){
		fprintf(stdout, "%d : %d\n", i, tks[i].value);
	}
	
	return root;
}


node_t assembly_expression(token_t* tokens, int* current_pos, int tokens_size){
	uint8_t last_op = 255;
	int last_op_index = 0;

	node_t node = (node_t){
		.attr = {0},
		.childs = create_array(2, sizeof(node_t)),
		.type = BINARY_OPERATION,
		.value = 242,
	};

	//find the least worth operation
	for(int i = *current_pos; i < tokens_size; i += 1){
		if(tokens[i].type > OPERATORS_GROUP_START && tokens[i].type < OPERATORS_GROUP_END){
			if(tokens[i].type < last_op){
				last_op = tokens[i].type;
				last_op_index = i;
			}
		}
	}
	//if we have no op it means that block is value
	if(last_op == 255){
		node.value = tokens[*current_pos].value;
		//fprintf(stdout, "booo\n");
		//fprintf(stdout, "val : %d on indx : %d\n", node.value, *current_pos);
		node.type = VALUE;
		return node;
	}

	node_t left = assembly_expression(tokens, current_pos, last_op_index);
	last_op_index += 1;
	node_t right = assembly_expression(tokens, &last_op_index, tokens_size);

	((node_t*)node.childs.data)[0] = left;
	((node_t*)node.childs.data)[1] = right;
	node.childs.size = 2;

	return node;
}


node_t assembly_node(token_t* tokens, int* current_pos, int tokens_size){
	node_t node = {0};
	token_node_type(&node, tokens[*current_pos]);
	
	switch(node.type){
		//
	}
	return node;
}

// node_t assembly_expression(token_t* tokens, int current_pos, int tokens_size){
// 	node_t node = (node_t){
// 		.attr = {0},
// 		.childs = create_array(2, sizeof(node_t)),
// 		.type = BINARY_OPERATION,
// 	};
	
// 	//найти самую младшую операцию(например сложение)
// 	//выделить необходимые для нее части
// 	//повторить для каждой части

// 	token_node_type(&node, tokens[current_pos + 1]);

// 	node_t* childs = node.childs.data;
// }
node_t token_node_type(node_t* inode, token_t token){
	node_t* node = malloc(sizeof(node_t)); //fix memory leak
	if(inode != NULL) node = inode;

	switch(token.type){
		case KEYWORD_IF:
			node->type = IF_NODE; 
		break;
		
		case KEYWORD_VAR:
			node->type = LET_NODE;
		break;
		
		// case OPERATOR_PLUS:
		// 	node->type = BINARY_OPERATION; 
		// 	node->op = ADD_OPT;
		// break;
		

		// case OPERATOR_MINUS:
		// 	node->type = BINARY_OPERATION;
		// 	node->op = SUB_OPT;
		// break;
		

		case OPERATOR_EQUAL:
			node->type = BINARY_OPERATION;
			node->op = EQUAL_OPT;
		break;
	}
	return *node;
}