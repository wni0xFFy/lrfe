#include <stdio.h>
#include <lexer.h>
#include <stdlib.h>
#include <parser.h>
#include <codegen.h>
#include <string.h>
#include <semantic.h>
#include <asm.h>

void view_tokens(dynamic_array_t tokens);
void cut_str(char* str);

int main(int argc, char* argv[]){
	dynamic_array_t vrs = create_array(256, 1);
	assembly(&vrs, "mov eax 0x4 add esp 0x1", 24);

	dynamic_array_t bytes = create_elf_bytes(vrs);

	//work with fille
	cut_str(argv[1]);
	FILE* output = fopen(argv[1], "wb");
	uint8_t* bts = bytes.data;
	fwrite(bts, 1, bytes.size, output);
	fclose(output);

	return 0;
	return 1;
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

	dynamic_array_t* tkens = tokens(buffer, s);
	if(tkens == NULL){fprintf(stdout, "not enough memory\n"); return 1;}
	dynamic_array_t ins = {0};
	//dynamic_array_t vrs = create_array(256, 1);

	node_t root = nodes(tkens);
	give_adresses(&vrs, &root, 0);
	if(semantic_check(&root)){
		return 1;
	};
	generate_init(&ins);
	gen_node(&ins, &vrs, root);
	generate_exit(&ins);

	// dynamic_array_t bytes = create_elf_bytes(ins);

	// //work with fille
	// cut_str(argv[1]);
	// FILE* output = fopen(argv[1], "wb");
	// uint8_t* bts = bytes.data;
	// fwrite(bts, 1, bytes.size, output);
	// fclose(output);

	// //cleaning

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
