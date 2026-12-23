#define _POSIX_C_SOURCE 200809L
#include "code-output.h"

bool code_out_init(CodeOutput* out){
    *out = (CodeOutput){0};
    out->main_code = open_memstream(&out->main_buf, &out->mainLen);
    out->types_code = open_memstream(&out->types_buf, &out->typesLen);
    out->functions_code = open_memstream(&out->funcitons_buf, &out->funcitonsLen);
    out->prot_code = open_memstream(&out->prot_buf, &out->protLen);
    out->includes_code = open_memstream(&out->includes_buf, &out->includesLen);
    return out->main_code
        && out->types_code
        && out->functions_code
        && out->prot_code
        && out->includes_code;
}

bool code_out_write(CodeOutput* out, const char* path){
    FILE* streams[] = {
        out->includes_code,
        out->types_code,
        out->prot_code,
        out->functions_code,
        out->main_code
    };
    char** bufs[] = {
        &out->includes_buf,
        &out->types_buf,
        &out->prot_buf,
        &out->funcitons_buf,
        &out->main_buf
    };
    FILE* f = fopen(path, "w");
    bool ok = (f != NULL);
    for(int i = 0;i < 5; i++){
        if (fclose(streams[i]) != 0) ok = false;
        else if (f && fputs(*bufs[i], f) == EOF) ok = false;
        free(*bufs[i]);
        fputs("\n", f);
    }
    fclose(f);
    *out = (CodeOutput){0};
    return ok;
}
