#pragma once

typedef struct {
    void* data;
    int size;
    int element_size;
    int capacity;
} Vector;

Vector vec_new(int element_size);
void vec_free(Vector vec);
void vec_push_raw(Vector* vec, const void* value);

#define vec_get(vec, type, index) (((type*)(vec).data)[index])
#define vec_push(vec, type, val) vec_push_raw(&(vec), (type[]){val})
