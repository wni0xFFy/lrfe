#pragma once 

#include <coreutils.h>

typedef struct{
    char* msg; 
    int priority;   
    int module_magic; 
    unsigned long line;
} error_t;

int8_t reg_error(dynamic_array_t* errs, error_t err);
int8_t show_errors(dynamic_array_t* errs);