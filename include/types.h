#pragma once

#define TYPE_LIST \
    X(NUL,      "nul",    ""       ,     "",     -1)  \
    X(I8,       "i8",    "int8_t",     "%d",   0)  \
    X(I16,      "i16",    "int16_t",     "%hd",   0)  \
    X(I32,      "i32",    "int32_t",     "%d",    1)  \
    X(I64,      "i64",    "int64_t",     "%lld",  2)  \
    X(F32,      "f32",    "float",       "%f",    3)  \
    X(F64,      "f64",    "double",      "%f",    4)  \
    X(STRING,   "str",    "const char*", "%s",   -1)  \
    X(BOOL,     "bool",   "char",        "%d",   -1)  \
    X(BLOCK,    "block",  "char",        "%d",   -1)  \

typedef enum{
    TYPE_NONE,
    #define X(id, name, c, fmt, rank) id,
    TYPE_LIST
    #undef X
    TYPE_COUNT
} Type;

const char* typeToC(Type t);
const char* typeToFmt(Type t);
int typeRank(Type t);
Type promote(Type l, Type r);
const char* typeToStr(Type t);
