#include <stdlib.h>
#include "tokens.h"

typedef struct {
    const char *text;
    TokenType type;
} Punct;

char *read_file(const char *path, size_t *out_len);
Token* tokenize(char* data);
const Punct *match_punct(const char *s);
