#include "tokens.h"

typedef struct{
    Type* inputs;
    Type* outputs;
} BlockSignature;

typedef struct{
    BlockSignature sig;
    char* name;
} BlockContext;

typedef struct{
    char* name;
    BlockSignature sig;
    const Token* body;
    int body_len;
    int line;
} BlockDeclaration;

typedef struct{
    char* key;
    BlockContext value;
} FunctionEntry;

typedef struct{
    BlockDeclaration* blocks;
    FunctionEntry* funcs;
} Program;

typedef struct{
    const Token* tokens;
    int count;
    int pos;
} BlockParser;

BlockParser block_parser_new(const Token* tokens, int size);
void block_parser_parse(BlockParser* p, Program* out);
void program_free(Program* program);
