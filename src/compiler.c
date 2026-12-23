#include "compiler.h"
#include "vector.h"
#include "lexer.h"
#include "tokens.h"
#include "block-parser.h"
#include <stdio.h>
#include "stb_ds.h"

void CompileFile(const char* src, const char* output){
    size_t len;
    char* data = read_file(src, &len);
    if(!data){
        fprintf(stderr, "failed to open file: %s\n", src);
        return;
    }
    Token* tokens = tokenize(data);
    int tokens_count = arrlen(tokens);
    for(int i = 0; i < tokens_count; i++){
        printf("%s ", tokenToStr(tokens[i].tokType));
    }
    printf("\n");
    Program pr;
    BlockParser parser = block_parser_new(tokens, tokens_count);
    block_parser_parse(&parser, &pr);
    for(int i = 0; i < arrlen(pr.blocks); i++){
        BlockDeclaration decl = pr.blocks[i];
        printf("%d:\n", i);
        for(int j = 0; j < arrlen(decl.body); j++){
            printf("%s\n", tokenToStr(decl.body[j].tokType));
        }
    }

    arrfree(tokens);
    free(data);
}
