#include <parser.h>
#include <stdio.h>
#include <coreutils.h>
#include <stdlib.h>
#include <string.h>
#include "_internal_parser.h"
#include <error.h>

#define PRECEDENCE_PLACEHOLDER 16000

node_t parse_assign(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors);
node_t parse_let(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors);
node_t build_node(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors);
node_t parse_if(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors);
node_t parse_print(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors);
node_t parse_while(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors);
node_t parse_fn(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors);

node_t nodes(dynamic_array_t* tokens, dynamic_array_t* errors){
	int current_pos = 0;
	node_t root = (node_t){
		.attr = {0},
		.childs = create_array(2, sizeof(node_t)),
		.type = CODEBLOCK_NODE,
	};

	while(current_pos < tokens->size){
		node_t node =  build_node(tokens->data, &current_pos, tokens->size, errors);
		if(node.type != UNDEFINED_NODE) append_node(&root.childs, node);
	}
	
	give_magic(&root, 1);
	return root;
}

node_t assembly_expression(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors){
	for(int i = *current_pos; i < tokens_size; i++){
		if(tokens[i].type == OPEN_CODE_BLOCK || tokens[i].type == NEWLINE || tokens[i].type == CLOSE_CODE_BLOCK){
			tokens_size = i;
			break;
		}
	}

	if(tokens[*current_pos].type == NEWLINE || *current_pos == tokens_size){
		reg_error(errors, (error_t){.msg = "expected identifier or literal", .line = tokens[*current_pos].line});
		return (node_t){.type = BINARY_OPERATION};
	}

	int16_t last_op = PRECEDENCE_PLACEHOLDER;
	int last_op_index = 0;
	int start_pos = *current_pos;

	node_t node = (node_t){
		.childs = create_array(2, sizeof(node_t)),
		.type = BINARY_OPERATION,
	};

	//check is expression legal?
	for(int i = *current_pos; i < tokens_size; i++){
		token_type tp = tokens[i].type;
		switch(tp){
			case NUM_LITERAL: break;
			case VARIABLE: break; 
			case OPERATOR_DIV: break;
			case OPERATOR_EQUAL: break;
			case OPERATOR_FEWER: break;
			case OPERATOR_GREATER: break;
			case OPERATOR_MINUS: break;
			case OPERATOR_MUL: break;
			case OPERATOR_PLUS: break;
			case OPEN_BRACKET: break;
			case CLOSE_BRACKET: break;
			default: {
				reg_error(errors, (error_t){.msg = "expected ';' after expression", .line = tokens[*current_pos].line});	
				node.type = UNKNOWN;
				*current_pos = tokens_size;
				return node;
			}	
		}
		
	}
	//find the least worth operation
	for(int i = *current_pos; i < tokens_size; i += 1){
		if(tokens[i].type > OPERATORS_GROUP_START && tokens[i].type < OPERATORS_GROUP_END){
			operation_type type = tokentype_to_optype(tokens[i].type);
			int prec = get_op_precedence(type);
			if(prec <= last_op){
				last_op = prec;
				last_op_index = i;
				node.op = type;	
			}
		}
	}

	//if we have no op it means that block is value
	if(last_op == PRECEDENCE_PLACEHOLDER){
		switch(tokens[start_pos].type){
			case NUM_LITERAL:
				node.type = VALUE;
				node.value = tokens[start_pos].value;	
				break;
			case VARIABLE:
				node.type = IDENTIFIER;
				memcpy(node.name, tokens[start_pos].str_view, tokens[start_pos].str_view_lenght);
				if(tokens[start_pos + 1].type == OPEN_BRACKET && tokens[start_pos + 2].type == CLOSE_BRACKET){
					node.type = FN_CALL_NODE;
				}
				break;
			default:
				reg_error(errors, (error_t){.msg = "expected identifier or literal.", .line = tokens[start_pos].line});
		}

		node.line = tokens[tokens_size - 1].line;
		*current_pos = tokens_size;
		return node;
	}		

	node_t left = assembly_expression(tokens, &start_pos, last_op_index, errors);
	last_op_index += 1;	
	node_t right = assembly_expression(tokens, &last_op_index, tokens_size, errors);

	((node_t*)node.childs.data)[0] = left;	
	((node_t*)node.childs.data)[1] = right;
	node.childs.size = 2;

	*current_pos = tokens_size;
	return node;
}

node_t build_node(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors){
	node_t node = {0};
	switch(tokens[*current_pos].type){ 
		case KEYWORD_IF: node = parse_if(tokens, current_pos, tokens_size, errors); break;
		case KEYWORD_VAR: node = parse_let(tokens, current_pos, tokens_size, errors); break;
		case KEYWORD_PRINT: node = parse_print(tokens, current_pos, tokens_size, errors); break;
		case KEYWORD_WHILE: node = parse_while(tokens, current_pos, tokens_size, errors); break;
		case NUM_LITERAL: node = assembly_expression(tokens, current_pos, tokens_size, errors); break;
		case KEYWORD_FN: node = parse_fn(tokens, current_pos, tokens_size, errors); break;

		case VARIABLE:
			switch(tokens[*current_pos + 1].type){
				case ASSIGN: {
					node = parse_assign(tokens, current_pos, tokens_size, errors);
					break;
				}
				default: {
					node = assembly_expression(tokens, current_pos, tokens_size, errors); 
					break;
				}
			}
		break;

		case OPEN_CODE_BLOCK:
			int codeblock_start = *current_pos;

			*current_pos += 1;
			node = (node_t){
				.type = CODEBLOCK_NODE,
				.childs = create_array(2, sizeof(node_t))
			};
			node_t n = {0};
			while(tokens[*current_pos].type != CLOSE_CODE_BLOCK){
				if(*current_pos >= tokens_size){
					reg_error(errors, (error_t){.msg = "unclosed bracket", .line = tokens[codeblock_start].line});
					break;
				}
				n = build_node(tokens, current_pos, tokens_size, errors);
				if(n.type != UNDEFINED_NODE) append_node(&node.childs, n);
			}
			*current_pos += 1;
		break;

		case NEWLINE:
			*current_pos += 1;
			node.type = UNDEFINED_NODE;
		break;

		default:
			*current_pos += 1;
			node.type = UNDEFINED_NODE;
			reg_error(errors, (error_t){.msg = "unknown keyword", .line = tokens[*current_pos].line});
		break;
	}
	return node;
}

node_t parse_if(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors){
	node_t node = (node_t){
		.attr = {0},
		.childs = create_array(2, sizeof(node_t)),
		.type = IF_NODE,
	};
	*current_pos += 1;

	((node_t*)node.childs.data)[0] = assembly_expression(tokens, current_pos, tokens_size, errors);

	((node_t*)node.childs.data)[1] = build_node(tokens, current_pos, tokens_size, errors);
	
	node.childs.size += 2;
	return node;
}

node_t parse_while(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors){
	node_t node = parse_if(tokens, current_pos, tokens_size, errors);
	node.type = WHILE_NODE;
	return node;
}

node_t parse_print(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors){
	node_t node = (node_t){
		.childs = create_array(2, sizeof(node_t)),
		.type = PRINT_NODE,
	};

	*current_pos += 1;
	((node_t*)node.childs.data)[0] = assembly_expression(tokens, current_pos, tokens_size, errors);
	node.childs.size += 1;

	return node;
}

node_t parse_let(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors){
	node_t node = (node_t){
		.childs = create_array(2, sizeof(node_t)),
		.type = LET_NODE,
	};

	*current_pos += 1;
	((node_t*)node.childs.data)[0] = (node_t){
		.type = IDENTIFIER,
	};
	memcpy(((node_t*)node.childs.data)[0].name, tokens[*current_pos].str_view, tokens[*current_pos].str_view_lenght);
	((node_t*)node.childs.data)[0].name[tokens[*current_pos].str_view_lenght] = '\0';
	
	*current_pos += 1;
	if(tokens[*current_pos].type != ASSIGN){
		reg_error(errors, (error_t){.msg = "expected assignment.", .line = tokens[*current_pos -= 1].line});
		return node;
	}

	*current_pos += 1;
    
	((node_t*)node.childs.data)[1] = assembly_expression(tokens, current_pos, tokens_size, errors);	
	node.childs.size = 2;

	return node;
}

node_t parse_assign(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors){
	node_t node = (node_t){
		.childs = create_array(2, sizeof(node_t)),
		.type = ASSIGN_NODE,
	};

	((node_t*)node.childs.data)[0] = (node_t){
		.type = IDENTIFIER,
	};

	memcpy(((node_t*)node.childs.data)[0].name, tokens[*current_pos].str_view, tokens[*current_pos].str_view_lenght);
	((node_t*)node.childs.data)[0].name[tokens[*current_pos].str_view_lenght] = '\0';
	
	*current_pos += 2;
	((node_t*)node.childs.data)[1] = assembly_expression(tokens, current_pos, tokens_size, errors);
	node.childs.size = 2;
	return node;
}

node_t parse_fn(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors){
	node_t node = (node_t){
		.childs = create_array(2, sizeof(node_t)),
		.type = FN_NODE,
	};
	*current_pos += 1;

	((node_t*)node.childs.data)[0] = (node_t){
		.type = IDENTIFIER,
	};

	memcpy(((node_t*)node.childs.data)[0].name, tokens[*current_pos].str_view, tokens[*current_pos].str_view_lenght);
	((node_t*)node.childs.data)[0].name[tokens[*current_pos].str_view_lenght] = '\0';
	
	*current_pos += 1;

	if(tokens[*current_pos].type != OPEN_BRACKET){
		reg_error(errors, (error_t){.msg = "expected '('", .line = tokens[*current_pos - 2].line});
		return node;
	}

	while(tokens[*current_pos].type != CLOSE_BRACKET){
		if(tokens[*current_pos].type == OPEN_CODE_BLOCK){
			reg_error(errors, (error_t){.msg = "unclosed bracket", .line = tokens[*current_pos - 2].line});
			return node;
		}
		*current_pos += 1;
	}
	
	*current_pos += 1;

	((node_t*)node.childs.data)[1] = build_node(tokens, current_pos, tokens_size, errors);
	node.childs.size = 2;
	return node;
}