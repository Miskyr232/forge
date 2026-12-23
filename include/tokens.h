#pragma once

#include <stddef.h>
#include "types.h"
#include "stdbool.h"

#define TOKEN_LIST \
    X(PRINTLN, "println") \
    X(PRINT,   "print")   \
    X(LET,     "let")     \
    X(IF,      "if")      \
    X(END,     "end")   \
    X(ELSE,    "else")    \
    X(WHILE,   "while")   \
    X(IDENT,   "<ident>")   \
    X(NUM,     "<num>")     \
    X(FLOAT,   "<float>")   \
    X(STRING,  "<string>")  \
    X(PLUS,    "+")         \
    X(MINUS,   "-")         \
    X(STAR,    "*")         \
    X(SLASH,   "/")         \
    X(MOD,    "%")         \
    X(SET,    "!")         \
    X(LT,      "<")         \
    X(GT,      ">")         \
    X(EQ,      "==")        \
    X(NE,      "!=")        \
    X(LE,      "<=")        \
    X(GE,      ">=")        \
    X(AND,     "and")        \
    X(OR,      "or")        \
    X(NOT,     "not")         \
    X(LBLOCK,  "{")         \
    X(RBLOCK,  "}")         \
    X(LSQUARE, "[")         \
    X(RSQUARE, "]")         \
    X(ARROW,   "->")        \
    X(TYPE,    "type")      \
    X(DUP,     "dup")       \
    X(OVER,    "over")       \
    X(SWAP,    "swap")      \
    X(DROP,    "drop")      \
    X(EOF_,     "<eof>")     \
    X(DO,     "do")     \
    X(SLEEP,  "sleep")     \
    X(TO,     "to")     \
    X(AMP,     "&")     \
    X(RET,     "ret")

typedef enum {
    TOKEN_NONE,
#define X(name, text) TOKEN_##name,
    TOKEN_LIST
#undef X
    TOKEN_COUNT
} TokenType;

typedef enum {
    NoneValueToken,
    StringValueToken,
    NumValueToken,
    FloatValueToken,
    TypeToken,
    IdenToken
} TokenKind;

typedef struct{
    TokenType tokType;
    TokenKind kind;
    const char* start;
    size_t len;
    int line, col;
    Type type;
    bool isRef;
} Token;

TokenType keyword_token_type(const char *s, size_t len);
Type keyword_type(const char* s, size_t len);
TokenType operator_type(const char *s, size_t *len);
const char* tokenToStr(TokenType type);
