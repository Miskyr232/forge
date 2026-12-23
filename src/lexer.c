#include "lexer.h"
#include "stdio.h"
#include "tokens.h"
#include <ctype.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "stb_ds.h"
#include "compile-utils.h"

static const Punct puncts[] = {
    // сначала из двух символов
    {"->", TOKEN_ARROW}, {"==", TOKEN_EQ}, {"!=", TOKEN_NE},
    {"<=", TOKEN_LE},    {">=", TOKEN_GE}, {"&&", TOKEN_AND},
    {"||", TOKEN_OR},
    // потом из одного
    {"{", TOKEN_LBLOCK},  {"}", TOKEN_RBLOCK},
    {"[", TOKEN_LSQUARE}, {"]", TOKEN_RSQUARE},
    {"+", TOKEN_PLUS},    {"-", TOKEN_MINUS},
    {"*", TOKEN_STAR},    {"/", TOKEN_SLASH},
    {"%", TOKEN_MOD},     {"!", TOKEN_SET},
    {"<", TOKEN_LT},      {">", TOKEN_GT},
    {"&", TOKEN_AMP},
};

char *read_file(const char *path, size_t *out_len) {
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;

    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return NULL;
    }
    long size = ftell(f);
    if (size < 0) {
        fclose(f);
        return NULL;
    }
    rewind(f);

    char *buf = malloc((size_t)size + 1);
    if (!buf) {
        fclose(f);
        return NULL;
    }

    size_t n = fread(buf, 1, (size_t)size, f);
    fclose(f);

    if (n != (size_t)size) {
        free(buf);
        return NULL;
    }

    buf[n] = '\0';
    if (out_len)
        *out_len = n;
    return buf;
}
const Punct *match_punct(const char *s) {
    for (size_t i = 0; i < sizeof puncts / sizeof puncts[0]; i++) {
        if (strncmp(s, puncts[i].text, strlen(puncts[i].text)) == 0)
            return &puncts[i];
    }
    return NULL;
}
Token* tokenize(char *buf) {
    Token* tokens = NULL;
    int line = 0;
    int col = 0;
    for (size_t i = 0; buf[i] != '\0'; i++) {
        unsigned char c = (unsigned char)buf[i];
        col++;
        if(c == '\n'){
            line++;
            col = 0;
            continue;
        }else if (isspace(c)) {
            continue;
        }else if(isdigit(c)){
            size_t start = i;
            TokenType tokType = TOKEN_NUM;
            TokenKind kind = NumValueToken;
            Type type = I32;
            while(isdigit(buf[i]))
                i++;
            while(buf[i] == '.' && isdigit(buf[i + 1])){
                tokType = TOKEN_FLOAT;
                kind = FloatValueToken;
                type = F32;
                i++;
                while(isdigit(buf[i]))
                    i++;
            }
            int len = i - start;
            Token t = {tokType, kind, buf + start, len, line, col, type, false};
            arrput(tokens, t);
            col += len - 1;
            i--;
        }else if(buf[i] == '"'){
            size_t start = i++;
            while (buf[i] != '\0' && buf[i] != '\n' && buf[i] != '"') {
                if (buf[i] == '\\' && buf[i + 1] != '\0' && buf[i + 1] != '\n')
                    i++;
                i++;
            }
            if (buf[i] == '"') {
                Token t = { TOKEN_STRING, StringValueToken, buf + start + 1, i - start - 1, line, col, STRING, false};
                arrput(tokens, t);
                col += (int)(i - start);
            } else {
                fprintf(stderr, "%d:%d: str was never closed\n", line + 1, col);
                col += (int)(i - start) - 1;
                i--;
            }
        }else if (isalnum(c) || c == '_') {
            size_t start = i;
            while (isalnum(buf[i]) || (buf[i] == '_'))
                i++;
            size_t len = i - start;
            TokenType tokType = keyword_token_type(buf + start, len);
            Type type = keyword_type(buf + start, len);
            if(type != NUL)
                tokType = TOKEN_TYPE;
            TokenKind kind = NoneValueToken;
            if(tokType == TOKEN_IDENT)
                kind = IdenToken;
            Token t = {tokType, kind, buf + start, len, line, col, type, false};
            arrput(tokens, t);
            col += len - 1;
            i--;
        }else{
            const Punct* p = match_punct(buf + i);
            if(!p)
                compile_error(line, "Unknown character '%c'", c);
            int len = strlen(p->text);
            Token t = {p->type, NoneValueToken, buf + i, len, line, col, NUL, false};
            arrput(tokens, t);
            col += len - 1;
            i += len - 1; // another +1 makes for
        }
    }
    return tokens;
}
