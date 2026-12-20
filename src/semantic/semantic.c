#include <semantic.h>
#include <coreutils.h>
#include <parser.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct{
    char* name;
    node_t creator;
} identifier_scope;

int semantic_check_node(node_t node, dynamic_array_t* vars);
int create_symbol_table(dynamic_array_t* symbols, node_t root);

node_t* collector(node_t* root, dynamic_array_t* symbols, dynamic_array_t* vars);
node_t* checker(dynamic_array_t* symbols, dynamic_array_t* creations);

uint8_t push_identifier_scope(dynamic_array_t* symbols, identifier_scope symbol);
uint8_t push_identifier(dynamic_array_t* ids, node_t id);
uint8_t check_var(dynamic_array_t vars, token_t var);
uint8_t find_in_tree(node_t src, node_t value);

int semantic_check(node_t* root){
    dynamic_array_t symbols = create_array(16, sizeof(identifier_scope));
    dynamic_array_t vars = create_array(16, sizeof(node_t));
    create_symbol_table(&symbols, *root);
    for(int i = 0; i < symbols.size; i++){
        char* name = ((identifier_scope*)symbols.data)[i].name;
        node_t* creator = &((identifier_scope*)symbols.data)[i].creator;
        fprintf(stdout, "[SEMANTIC] CREATED IDENTIFIER : %s from creator with type %s\n", name, nodetype_string(creator->type));
    }

    collector(root, &symbols,&vars);
    for(int i = 0; i < vars.size; i++){
        char* name = ((node_t*)vars.data)[i].name;
        fprintf(stdout, "[SEMANTIC] FOUND IDENTIFIER : %s\n", name);
    }

    checker(&vars, &symbols);
}   

node_t* checker(dynamic_array_t* symbols, dynamic_array_t* creations){
    identifier_scope* ids_create = (identifier_scope*)creations->data;
    node_t* ids = (node_t*)symbols->data;

    for(int i = 0; i < symbols->size; i++){
        node_t id = ids[i];
        node_t creator = (node_t){.magic = 0};
        //find creation
        for(int j = 0; j < creations->size; j++){
            if(strcmp(id.name, ids_create[j].name) == 0){
                fprintf(stdout, "[SEMANTIC] FIND!\n");
                creator = (ids_create[j].creator);
            }
        }
  
        uint8_t exists = find_in_tree(creator, id);
        if(exists == 0){
            fprintf(stdout, "[SEMANTIC] Error : %s variable doesn't exists\n", ids[i].name);
        }
    }
}

uint8_t find_in_tree(node_t src, node_t value){
    if(src.magic == 0) return 0;
    if(src.magic == value.magic){
        return 1;
    }
    node_t* src_childs = src.childs.data;
    for(int i = 0; i < src.childs.size; i++){
        int res = find_in_tree(src_childs[i], value);
        if(res == 1) return 1;
    }
    return 0;
}

node_t* collector(node_t* root, dynamic_array_t* symbols, dynamic_array_t* vars){
    if(root->type == IDENTIFIER){
        push_identifier(vars, *root);
    }

    for(int i = 0; i < root->childs.size; i++){
      collector(&((node_t*)root->childs.data)[i], symbols, vars);
    }  
    return NULL;
}
int create_symbol_table(dynamic_array_t* symbols, node_t root){
    for(int i = 0; i < root.childs.size; i++){
        if(((node_t*)root.childs.data)[i].type == LET_NODE){
            node_t* node = &((node_t*)root.childs.data)[i];
            fprintf(stdout, "JD:JDK:JDL root type %d\n", root.type);
            identifier_scope scope = {
                .name = &((node_t*)node->childs.data)[0].name[0],
                .creator = root,
            };
            push_identifier_scope(symbols, scope);
        }
    }
    for(int i = 0; i < root.childs.size; i++){
        create_symbol_table(symbols, ((node_t*)root.childs.data)[i]);
    }
}

uint8_t push_identifier_scope(dynamic_array_t* symbols, identifier_scope symbol){
    if(check_array_capacity(symbols, sizeof(identifier_scope))){
        return 1;
    }
    ((identifier_scope*)symbols->data)[symbols->size] = symbol;
    symbols->size += 1;
    return 0;
}

uint8_t push_identifier(dynamic_array_t* ids, node_t id){
    if(check_array_capacity(ids, sizeof(node_t))){
        return 1;
    }
    ((node_t*)ids->data)[ids->size] = id;
    ids->size += 1;
    return 0;
}