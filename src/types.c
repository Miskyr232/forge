#include "types.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

const char *typeToC(Type t) {
  switch (t) {
#define X(id, name, c, fmt, rank)                                              \
  case id:                                                                     \
    return c;
    TYPE_LIST
#undef X
  default:
    return "";
  }
}

const char *typeToFmt(Type t) {
  switch (t) {
#define X(id, name, c, fmt, rank)                                              \
  case id:                                                                     \
    return fmt;
    TYPE_LIST
#undef X
  default:
    return "";
  }
}

int typeRank(Type t) {
  switch (t) {
#define X(id, name, c, fmt, rank)                                              \
  case id:                                                                     \
    return rank;
    TYPE_LIST
#undef X
  default:
    return -1;
  }
}

Type promote(Type l, Type r) {
  int a = typeRank(l), b = typeRank(r);
  int m = MAX(a, b);
  // integer promotion: I16 + I16 → I32, как в C
  if (m == 0)
    m = 1;
  switch (m) {
  case 1:
    return I32;
  case 2:
    return I64;
  case 3:
    return F32;
  case 4:
    return F64;
  }
  return NUL;
}

const char *typeToStr(Type t) {
  switch (t) {
#define X(id, name, c, fmt, rank)                                              \
  case id:                                                                     \
    return name;
    TYPE_LIST
#undef X
  default:
    return "";
  }
}
