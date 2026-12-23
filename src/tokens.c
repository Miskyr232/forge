#include "tokens.h"
#include <string.h>
#include <ctype.h>

static const char *const token_text[TOKEN_COUNT] = {
    [TOKEN_NONE] = "<none>",
#define X(name, text) [TOKEN_##name] = text,
    TOKEN_LIST
#undef X
};

TokenType keyword_token_type(const char *s, size_t len) {
    for (int t = TOKEN_NONE + 1; t < TOKEN_COUNT; t++) {
        if (strlen(token_text[t]) == len && memcmp(token_text[t], s, len) == 0)
            return (TokenType)t;
    }
    return TOKEN_IDENT;
}

Type keyword_type(const char* s, size_t len){
    for (int t = TYPE_NONE + 1; t < TYPE_COUNT; t++) {
        if (strlen(typeToStr(t)) == len && memcmp(typeToStr(t), s, len) == 0)
            return (Type)t;
    }
    return NUL;
}

TokenType operator_type(const char *s, size_t *len) {
    TokenType best = TOKEN_NONE;
    *len = 1;
    size_t best_len = 0;

    for (int t = TOKEN_NONE + 1; t < TOKEN_COUNT; t++) {
        if (t == TOKEN_IDENT || t == TOKEN_NUM || t == TOKEN_FLOAT ||
            t == TOKEN_STRING || t == TOKEN_EOF_ ||
            isalpha((unsigned char)token_text[t][0]))
            continue;

        size_t n = strlen(token_text[t]);
        if (n > best_len && strncmp(s, token_text[t], n) == 0) {
            best = (TokenType)t;
            best_len = *len = n;
        }
    }
    return best;
}

const char* tokenToStr(TokenType type){
    return token_text[type];
}
