#include <stdio.h>
#include <lexer.h>
#include <stdlib.h>
#include <parser.h>
#include <codegen.h>
#include <string.h>
#include <semantic.h>
#include <asm.h>
#include <error.h>

typedef struct{
	uint8_t print;
	uint8_t semantic;
	uint8_t generate;
	uint8_t view_tokens;
} args_t;

void view_tokens(dynamic_array_t tokens);
void cut_str(char* str);
args_t search_arguments(char** str, int count);

int main(int argc, char* argv[]){
	args_t arg = search_arguments(argv, argc);
	if(argc < 2) {
		fprintf(stdout, "no input files\n");
		return -1;
	}
	FILE* f = fopen(argv[1], "rb");
	if(f == NULL) {fprintf(stdout,"%s can't open file\n", argv[1]); return 1;}
	fseek(f, 0, SEEK_END);
	int s = ftell(f) + 1;
	rewind(f); 
	char* buffer = malloc(s);
	fread(buffer, 1, s, f);
	buffer[s - 1] = '\n';

	dynamic_array_t errors = create_array(16, sizeof(error_t));
	dynamic_array_t* tkens = tokens(buffer, s);
	if(tkens == NULL){fprintf(stdout, "not enough memory\n"); return 1;}
	dynamic_array_t ins = {0};
	dynamic_array_t vrs = create_array(256, 1);

	node_t root = nodes(tkens, &errors);
	give_adresses(&vrs, &root, 0);

	if(arg.print) print_tree(root, 0);
	if(arg.view_tokens) view_tokens(*tkens);

	if(arg.semantic && semantic_check(&root, &errors)){
		show_errors(&errors);
		return 1;
	}	
	


	show_errors(&errors);
	if(errors.size > 0) return 1;
	if(!arg.generate) return 0;
	generate_init(&ins);
	gen_node(&ins, &vrs, root);
	generate_exit(&ins);

	dynamic_array_t bytes = create_elf_bytes(ins);

	//work with file
	cut_str(argv[1]);
	FILE* output = fopen(argv[1], "wb");
	uint8_t* bts = bytes.data;
	fwrite(bts, 1, bytes.size, output);
	fclose(output);

	//cleaning

	free(buffer);
	delete_array(vrs);
	delete_array(ins);
	delete_array(bytes);
	return 0;
}

void view_tokens(dynamic_array_t tokens){
	token_t* tks = tokens.data;

	for(int i = 0; i < tokens.size; i++){
		fprintf(stdout, "%lu : %s\n", tks[i].line, token_to_string((int)tks[i].type));
	}
}

void cut_str(char* str){
	int i = 0;
	while(str[i] != '.' && str[i] != '\0'){
		i += 1;
	}
	str[i] = '\0';
}

args_t search_arguments(char** str, int count){
	args_t arg = {0};

	for(int i = 0; i < count; i++){
		if(str[i][0] == '-'){
			switch(str[i][1]){
				case 'p': arg.print = 1; break;
				case 's': arg.semantic = 1; break;
				case 'g': arg.generate = 1; break;
				case 't': arg.view_tokens = 1; break;
			}
		}
	}

	return arg;
}