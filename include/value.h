#pragma once

#include "types.h"

typedef enum{
    VAL_DEF,
} ValueKind;

typedef struct{
    Type type;
    char* code;
    ValueKind kind;
} Value;
