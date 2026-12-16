#include <stdio.h>
#include <lexer.h>
#include <stdlib.h>
#include <parser.h>
// #include <syntax.h>
#include <codegen.h>
#include <string.h>
//#include <semantic.h>
//#include <assembly.h>

typedef enum{
	FULL,
	TOKENS,
	TOKENS_PARSING,
	TOKENS_PARSING_SYNTAX,
} workmode_t;

workmode_t G_MODE = FULL;

void view_tokens(dynamic_array_t tokens);
void cut_str(char* str);

int main(int argc, char* argv[]){
	if(argc < 2) {
		fprintf(stdout, "no input files\n");
		return -1;
	}
	if(argc > 2){
		struct table{
			char* str;
			workmode_t mode;
		};

		struct table tbl[] = {
			(struct table){.str = "t", .mode = TOKENS},
			(struct table){.str = "n", .mode = TOKENS_PARSING},
			(struct table){.str = "s", .mode = TOKENS_PARSING_SYNTAX},
		};
		for(unsigned long i = 0; i < sizeof(tbl) / sizeof(struct table); i++){
			if(memcmp(argv[2], tbl[i].str, 1) == 0) G_MODE = tbl[i].mode;
		}
	}
	FILE* f = fopen(argv[1], "rb");
	if(f == NULL) {fprintf(stdout,"%s can't open file\n", argv[1]); return 1;}
	fseek(f, 0, SEEK_END);
	int s = ftell(f) + 1;
	rewind(f); 
	char* buffer = malloc(s);
	fread(buffer, 1, s, f);
	buffer[s - 1] = '\n';

	dynamic_array_t* tkens = tokens(buffer, s);
	if(tkens == NULL){fprintf(stdout, "not enough memory\n"); return 1;}
	node_t root = {0};
	dynamic_array_t ins = {0};
	dynamic_array_t vrs = create_array(256, 1);

	// switch(G_MODE){
	// 	case TOKENS:
	// 		view_tokens(*tkens);
	// 		return 0;
	// 	case TOKENS_PARSING:
	// 		view_tokens(*tkens);
	// 		root = nodes(tkens);
	// 		return 0;
	// 	case TOKENS_PARSING_SYNTAX:
	// 		view_tokens(*tkens);
	// 		root = nodes(tkens);
	// 		return syntax_checker(&root);
	// 	default:
	// 		break;
	// }

	root = nodes(tkens);
	give_adresses(&vrs, &root, 0);
	fprintf(stdout, "\n\nvrs cnt : %d", vrs.size);
	uint8_t define_stack_offset(dynamic_array_t vars, char* name);
	int i = define_stack_offset(vrs, ((node_t*)((node_t*)root.childs.data)[0].childs.data)[0].name);
	fprintf(stdout, "offst : %d", i);
	// for(int i = 0; i < root.child_count; i++){
	// 	if(root.child[i].flags != 0) fprintf(stdout, "0");
	// }
	// callstack_t st = create_stack(16);
	// dynamic_array_t arr = create_array(16, sizeof(instruction));
	// fprintf(stdout, "%d", root.child[0].token.type);
	// for(int i = 0; i < root.child_count; i++){
	// 	gen_inst(&arr, &st, &root.child[i]);
	// }
	//gen_inst(&arr,&st, &root.child[1]);

	//fprintf(stdout, "\n%d, %d", arr.size, ((instruction*)arr.data)[arr.size - 1].args->str_view_lenght);
	//return 1;
	// if(syntax_checker(&root)){
	// 	fprintf(stdout, "Can't compile, errors.");
	// 	return 1;
	// }
	// if(semantic_check(&root)){	
	// 		fprintf(stdout, "Semantic Errors.");
	// }
	// give_adresses(&vrs,&root,0);
	generate_init(&ins);
	gen_node(&ins, &vrs, root);
	// for(int i = 0; i < root.child_count; i++){
	// 	gen_node(&ins,&vrs, root.child[i]);
	// }
	generate_exit(&ins);

	dynamic_array_t bytes = create_elf_bytes(ins);

	//work with fille
	cut_str(argv[1]);
	FILE* output = fopen(argv[1], "wb");
	uint8_t* bts = bytes.data;
	fwrite(bts, 1, bytes.size, output);
	fclose(output);

	//cleaning

	// free(buffer);
	// delete_array(vrs);
	// delete_array(ins);
	// delete_array(bytes);
	// return 0;
}

void view_tokens(dynamic_array_t tokens){
	token_t* tks = tokens.data;

	for(int i = 0; i < tokens.size; i++){
		fprintf(stdout, "%s", token_to_string((int)tks[i].type));
	}
}

void cut_str(char* str){
	int i = 0;
	while(str[i] != '.' && str[i] != '\0'){
		i += 1;
	}
	str[i] = '\0';
}
