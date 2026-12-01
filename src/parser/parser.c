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
	assembly_expression(tokens->data, &current_pos, tokens->size);
	// token_t* tks = tokens->data;

	// for(int i = 0; i < tokens->size; i++){
		
	// }
	
	return root;
}


node_t assembly_expression(token_t* tokens, int* current_pos, int tokens_size){
	uint8_t last_op = 255;
	uint8_t last_op_index = 0;
	node_t node = (node_t){
		.attr = {0},
		.childs = create_array(2, sizeof(node_t)),
		.type = BINARY_OPERATION,
		.value = 0,
	};

	for(; *current_pos < tokens_size; *current_pos += 1){
		if(tokens[*current_pos].type > OPERATORS_GROUP_START && tokens[*current_pos].type < OPERATORS_GROUP_END){
			if(tokens[*current_pos].type < last_op){
				//fprintf(stdout, "t: %d \n", tokens[*current_pos].type);
				last_op = tokens[*current_pos].type;
				last_op_index = *current_pos;
			}
		}
		//fprintf(stdout, "t: %d \n", tokens[*current_pos].type);
	}

	if(last_op == 255){
		node.value = tokens[*current_pos - tokens_size].value;
		fprintf(stdout, "booo\n");
		node.type = VALUE;
	}
	else {
		int pos = 0;
		node_t left = assembly_expression(tokens, &pos, last_op_index);
		//fprintf(stdout, "l : %d\n", left.value);
		last_op_index += 1;
		node_t right = assembly_expression(tokens, &last_op_index, tokens_size);
		//fprintf(stdout, "r : %d\n", right.value);
	}
	fprintf(stdout, "f : %d\n", node.type);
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