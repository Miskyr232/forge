#ifndef ERROR_H
#define ERROR_H

#if defined(__GNUC__) || defined(__clang__)
#define PRINTF_LIKE(fmt_idx, arg_idx) __attribute__((format(printf, fmt_idx, arg_idx)))
#else
#define PRINTF_LIKE(fmt_idx, arg_idx)
#endif

void compile_error(int line, const char* fmt, ...) PRINTF_LIKE(2, 3);

#endif
