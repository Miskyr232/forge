#pragma once

#include "stdio.h"
#include <stdlib.h>
#include <stdbool.h>

typedef struct{
    FILE* main_code;
    FILE* types_code;
    FILE* functions_code;
    FILE* prot_code;
    FILE* includes_code;

    char* main_buf;
    char* types_buf;
    char* funcitons_buf;
    char* prot_buf;
    char* includes_buf;
    size_t mainLen, typesLen, funcitonsLen, protLen, includesLen;
}CodeOutput;

bool code_out_init(CodeOutput* out);
bool code_out_write(CodeOutput* out, const char* path);
