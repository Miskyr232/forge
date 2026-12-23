#pragma once

#include "tokens.h"
#include "value.h"
#include "block-parser.h"
#include "code-output.h"
#include <stdio.h>

typedef struct {
    const Token* tokens;
    BlockSignature* sig;
    FunctionEntry* func;
    FILE* out;
    int line;

    Value* stack;
} BodyCompiler;

void add_includes(FILE* f);
void add_main(FILE* f);

void emit_binary(BodyCompiler* comp, char op);
Value popDefValue(BodyCompiler* comp);
void write_signature(FILE* f, const BlockDeclaration* decl);
void pushValue(BodyCompiler* comp, char* code, Type type);
Value popValue(BodyCompiler* comp, int line);

void compile_block(BlockDeclaration* decl, FunctionEntry* funcs, CodeOutput* output);
void compile_blocks(BlockDeclaration* blocks, FunctionEntry* func, CodeOutput* output);

void body_compiler_init(BodyCompiler* com, Token* tokens, FunctionEntry* func, FILE* out);
void body_compiler_compile(BodyCompiler* com);
void body_compiler_free(BodyCompiler* com);

void compile_file(const char* srcPath, const char* outputPath);
