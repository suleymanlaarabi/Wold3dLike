/*
** EPITECH PROJECT, 2025
** vec
** File description:
** vec header file
*/

#ifndef __MY_VEC_H__
    #define __MY_VEC_H__
    #include <stddef.h>
    #include <sys/types.h>
    #include <stdlib.h>
    #include <stdbool.h>

typedef struct my_vec_s {
    void *data;
    size_t elem_size;
    size_t length;
    size_t capacity;
} my_vec_t;

typedef void (*func_transform_t)(void *, void *, void *);

typedef struct {
    func_transform_t func;
    size_t new_size;
    void *data;
} vec_transform_t;

void my_vec_init(my_vec_t *vec, size_t elem_size, size_t capacity);
void my_vec_free(my_vec_t *vec);
void my_vec_free_allocated(my_vec_t *vec);
void my_vec_free_allocated_in(my_vec_t *vec);
bool my_vec_push(my_vec_t *vec, const void *element);
bool my_vec_pop(my_vec_t *vec, void *out_element);
const void *my_vec_get(const my_vec_t *vec, size_t i);
const void *my_vec_get_unsafe(const my_vec_t *vec, size_t i);
void *my_vec_get_mut(my_vec_t *vec, size_t i);
void *my_vec_emplace(my_vec_t *vec);
bool my_vec_remove_fast(my_vec_t *vec, size_t index);
bool my_vec_reserve(my_vec_t *vec, size_t min_capacity);
my_vec_t *new_vec(
    size_t element_size,
    size_t capacity
);
bool my_vec_emplace_bulk(my_vec_t *vec, size_t count);
void str_to_vector(my_vec_t *vec, char *str, const char *delim);
typedef my_vec_t string_t;
void my_vec_push_all(my_vec_t *vec, ...);
void my_vec_remove(my_vec_t *vec, size_t index);
void my_vec_remove_fastp(my_vec_t *vec, void *p);
uint my_vec_index(my_vec_t *vec, void *p);

// STRING
char *string_as_str(string_t *str);
void string_push_char(string_t *str, char c);
void string_push_str(string_t *str, char *new);
void string_concat(string_t *dest, string_t *new);
uint string_len(string_t *str);

#endif
