#include <error.h>
#include <coreutils.h>
#include <stdio.h>
int8_t reg_error(dynamic_array_t* errs, error_t err){
    if(check_array_capacity(errs, sizeof(error_t)) == 1) return 1;
    error_t* e = errs->data;
    e[errs->size] = err;
    errs->size += 1;
    return 0;
}

int8_t show_errors(dynamic_array_t* errs){
    error_t* e = errs->data;

    for(int i = 0; i < errs->size; i++){
        fprintf(stdout, "%lu : %s\n", e[i].line, e[i].msg);
    }
    return 1;
}