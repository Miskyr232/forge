#include "compiler.h"
#include "compile-utils.h"
#include "lexer.h"
#include "tokens.h"
#include "block-parser.h"
#include "code-output.h"
#include <stdio.h>
#include "stb_ds.h"
#include <stdarg.h>

static char** strings;

static char* strf(const char* fmt, ...){
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);

    char* s = malloc(n + 1);
    if (!s) abort();
    va_start(ap, fmt);
    vsnprintf(s, n + 1, fmt, ap);
    va_end(ap);

    arrput(strings, s);
    return s;
}

static void strings_free(void){
    for (int i = 0; i < arrlen(strings); i++) free(strings[i]);
    arrfree(strings);
}

void pushValue(BodyCompiler* comp, char* code, Type type){
    Value v = {type, code, VAL_DEF};
    arrput(comp->stack, v);
}

Value popValue(BodyCompiler* comp, int line){
    if(arrlen(comp->stack) == 0)
        compile_error(line, "Stack underflow");
    return arrpop(comp->stack);
}

void add_includes(FILE *f){
    fputs("#include <stdio.h>", f);
}

void add_main(FILE* f){
    fputs("int main(){\n f_main(); \n}", f);
}

void write_signature(FILE* f, const BlockDeclaration* decl){
    int outs = arrlen(decl->sig.outputs);
    int ins = arrlen(decl->sig.inputs);
    fprintf(f, "%s f_%s(", outs ? typeToC(decl->sig.outputs[0]) : "void", decl->name);
    if(ins == 0) fputs("void", f);
    for(int i = 0; i < ins; i++)
        fprintf(f, "%s%s a%d", i ? ", " : "", typeToC(decl->sig.outputs[i]), i);
    fputc(')', f);
}

void compile_block(BlockDeclaration* decl, FunctionEntry* funcs, CodeOutput* output){
    write_signature(output->prot_code, decl);
    fputs(";\n", output->prot_code);

    write_signature(output->functions_code, decl);
    fputs("{\n", output->functions_code);

    BodyCompiler comp;
    body_compiler_init(&comp, (Token*)decl->body, funcs, output->functions_code);
    body_compiler_compile(&comp);
    body_compiler_free(&comp);

    fputs("}\n", output->functions_code);
}

void compile_blocks(BlockDeclaration* blocks, FunctionEntry* func, CodeOutput* output){
    add_includes(output->includes_code);
    add_main(output->main_code);
    for(int i = 0; i < arrlen(blocks); i++){
        BlockDeclaration decl = blocks[i];
        compile_block(&decl, func, output);
    }
}

void body_compiler_init(BodyCompiler* com, Token* tokens, FunctionEntry* func, FILE* out){
    com->func = func;
    com->out = out;
    com->stack = NULL;
    com->tokens = tokens;
}

Value popDefValue(BodyCompiler* comp){
    Value value = popValue(comp, comp->line);
    if(value.kind != VAL_DEF)
        compile_error(comp->line, "Expected default value");
    return value;
}

void emit_binary(BodyCompiler* comp, char op){
    Value b = popDefValue(comp);
    Value a = popDefValue(comp);
    Value result = {
        .type = promote(a.type, b.type),
        .code = strf("(%s %c %s)", a.code, op, b.code),
        .kind = VAL_DEF
    };
    arrput(comp->stack, result);
}

void body_compiler_compile(BodyCompiler* comp){
    for(int i = 0; i < arrlen(comp->tokens); i++){
        Token token = comp->tokens[i];
        comp->line = token.line;
        if(token.tokType == TOKEN_STRING){
            pushValue(comp, strf("\"%.*s\"", token.len, token.start), STRING);
        }else if(token.tokType == TOKEN_NUM){
            pushValue(comp, strf("%.*s", token.len, token.start), I32);
        }else if(token.tokType == TOKEN_FLOAT){
            pushValue(comp, strf("%.*s", token.len, token.start), F32);
        }else if(token.tokType == TOKEN_PRINTLN){
            Value value = popValue(comp, token.line);
            fprintf(comp->out, "printf(\"%s\\n\", %s);\n", typeToFmt(value.type), value.code);
        }else if(token.tokType == TOKEN_PRINT){
            value value = popValue(comp, token.line);
            fprintf(comp->out, "printf(\"%s\", %s);\n", typeToFmt(value.type), value.code);
        }else if(token.tokType == TOKEN_PLUS){
            emit_binary(comp, '+');
        }else if(token.tokType == TOKEN_MINUS){
            emit_binary(comp, '-');
        }else if(token.tokType == TOKEN_STAR){
            emit_binary(comp, '*');
        }else if(token.tokType == TOKEN_SLASH){
            emit_binary(comp, '/');
        }
    }
}

void body_compiler_free(BodyCompiler* com){
    arrfree(com->stack);
}

void compile_file(const char* srcPath, const char* outputPath){
    size_t len;
    char* data = read_file(srcPath, &len);
    if(!data){
        fprintf(stderr, "failed to open file: %s\n", srcPath);
        return;
    }

    Token* tokens = tokenize(data);

    CodeOutput output;
    code_out_init(&output);
    Program pr;
    BlockParser parser = block_parser_new(tokens);
    block_parser_parse(&parser, &pr);

    compile_blocks(pr.blocks, pr.funcs, &output);

    code_out_write(&output, outputPath);

    program_free(&pr);

    arrfree(tokens);
    free(data);
    strings_free();
}
