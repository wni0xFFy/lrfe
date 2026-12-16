#include "_internal_codegen.h"
#include <codegen.h>
#include <coreutils.h>
#include <parser.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

uint8_t give_adresses(dynamic_array_t* vars, node_t* root, uint8_t last_address_offset){
	node_t* nds = root->childs.data;

	for(int i = 0; i < root->childs.size; i++){
		if(nds[i].type == LET_NODE){
			variable_t var = (variable_t){
				.name = &((node_t*)(nds[i].childs.data))[0].name[0],
				.name_size = strlen(((node_t*)(nds[i].childs.data))[0].name),
				.address_offset = last_address_offset - 1,
			};
			last_address_offset -= 1;
			if(push_variable(vars, var) == 1){
				fprintf(stdout,"damn wha?");
				return 1;
			}
		}
		if(nds[i].childs.size > 0){
			last_address_offset = give_adresses(vars, &nds[i], last_address_offset);
		}
	}
	return last_address_offset;
}
