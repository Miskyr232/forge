#include "vector.h"

#include <stdlib.h>
#include <string.h>

Vector vec_new(int element_size){
    return (Vector){
        .data = NULL,
        .size = 0,
        .element_size = element_size,
        .capacity = 0
    };
}

void vec_push_raw(Vector* vec, const void* value){
    if(vec->size + 1 > vec->capacity){
        int new_capacity = vec->capacity ? vec->capacity * 2 : 8;
        vec->capacity = new_capacity;
        vec->data = realloc(vec->data, new_capacity * vec->element_size);
    }
    memcpy((char*)vec->data + vec->size * vec->element_size, value, vec->element_size);
    vec->size++;
}

void vec_free(Vector vec){
    free(vec.data);
}
