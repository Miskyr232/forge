#include "block-parser.h"
#include "compile-utils.h"
#include "stb_ds.h"
#include "stdlib.h"
#include "tokens.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "stdbool.h"

BlockParser block_parser_new(const Token* tokens){
    return (BlockParser){
        tokens,
        arrlen(tokens),
        0
    };
}
/*
   {

   } name [type type -> type] let
*/
void block_parser_parse(BlockParser* p, Program* out){
    *out = (Program){0};
    sh_new_arena(out->funcs);
    int i = 0;
    while(i < p->count && p->tokens[i].tokType != TOKEN_EOF_){
        if(p->tokens[i].tokType != TOKEN_LBLOCK){
            compile_error(p->tokens[i].line, "Expected block declaration at top level");
            return;
        }
        Token* body = NULL;
        int blockLine = p->tokens[i].line;
        i++;

        int depth = 1;
        while (i < p->count){
            if (p->tokens[i].tokType == TOKEN_LBLOCK) depth++;
            if (p->tokens[i].tokType == TOKEN_RBLOCK && --depth == 0) break;
            arrput(body, p->tokens[i]);
            i++;
        }
        if(i >= p->count){
            compile_error(blockLine, "Unclosed block");
        }
        i++; // skip }
        if (i >= p->count || p->tokens[i].tokType != TOKEN_IDENT) {
            compile_error(blockLine, "Expected block name after %s", tokenToStr(TOKEN_RBLOCK));
        }

        int len = p->tokens[i].len;
        char* name = malloc(len + 1);
        int nameLine = p->tokens[i].line;
        if(!name)
            return;
        memcpy(name, p->tokens[i].start, len);
        name[len] = '\0';
        i++; // skip name

        if (i >= p->count || p->tokens[i].tokType != TOKEN_LSQUARE){
            compile_error(nameLine, "Expected '[' after block name '%s'", name);
        }
        i++; //skip [

        BlockSignature sig = {0};
        bool afterArrow = false;
        bool closed = false;
        while(i < p->count){
            Token token = p->tokens[i];
            if(token.tokType == TOKEN_RSQUARE){
                closed = true;
                i++;
                break;
            }

            if(token.tokType == TOKEN_ARROW){
                afterArrow = true;
            }else if(token.tokType == TOKEN_TYPE && token.type != NUL){
                Type type = token.type;

                if(afterArrow){
                    arrput(sig.outputs, type);
                }else{
                    arrput(sig.inputs, type);
                }
            }else{
                compile_error(nameLine, "Undefined token in block signature of '%s'", name);
            }
            i++;
        }

        if(!closed){
            compile_error(nameLine, "Unclosed block signature of '%s'", name);
        }
        if (i >= p->count || p->tokens[i].tokType != TOKEN_LET){
            compile_error(nameLine, "Expected 'let' after block '%s'", name);
        }
        i++; //skip let

        if(shgeti(out->funcs, name) != -1){
            compile_error(nameLine, "Duplicate block '%s'", name);
        }
        if(strcmp(name, "main") == 0){
            if((arrlen(sig.inputs) != 0)){
                compile_error(nameLine, "Main block must not to have inputs");
            }
            if((arrlen(sig.outputs) > 1)){
                compile_error(nameLine, "Main block must return only 1 param");
            }
            if((arrlen(sig.outputs) == 1) && sig.outputs[0] != I32){
                compile_error(nameLine, "Main block must to return i32 value");
            }
        }
        char* cName = name;

        BlockContext ctx = (BlockContext){sig, cName};
        BlockDeclaration decl = (BlockDeclaration){name, sig, body, arrlen(body), blockLine};
        shput(out->funcs, name, ctx);
        arrput(out->blocks, decl);
    }
}
void program_free(Program* program){
    for (ptrdiff_t i = 0; i < arrlen(program->blocks); i++){
        BlockDeclaration* d = &program->blocks[i];
        Token* tokens = (Token*)d->body;
        arrfree(tokens);
        arrfree(d->sig.inputs);
        arrfree(d->sig.outputs);
        free(d->name);
    }
    arrfree(program->blocks);
    shfree(program->funcs);
    *program = (Program){0};
}
