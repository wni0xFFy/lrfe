#pragma once

#include <parser.h>

node_t token_node_type(node_t* inode, token_t token);
node_t assembly_expression(token_t* tokens, int* current_pos, int tokens_size, dynamic_array_t* errors);
node_t assembly_node(token_t* tokens, int* current_pos, int tokens_size);
operation_type tokentype_to_optype(token_type type);
int get_op_precedence(operation_type type);
inline int is_keyword(token_t tk);
const char* nodetype_string(node_type type);
void append_node(dynamic_array_t* arr, node_t node);
int give_magic(node_t* root, int magic);