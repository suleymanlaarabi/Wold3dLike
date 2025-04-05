/*
** EPITECH PROJECT, 2024
** secured
** File description:
** vec header file
*/

#ifndef __MY_VEC_H__
    #define __MY_VEC_H__
    #include <stdlib.h>
    #include <stdbool.h>

typedef struct my_vec_s {
    void *data;
    size_t elem_size;
    size_t length;
    size_t capacity;
} my_vec_t;

void my_vec_init(my_vec_t *vec, size_t elem_size, size_t capacity);

void my_vec_free(my_vec_t *vec);

bool my_vec_push(my_vec_t *vec, const void *element);

bool my_vec_pop(my_vec_t *vec, void *out_element);

const void *my_vec_get(const my_vec_t *vec, size_t i);

void *my_vec_get_mut(my_vec_t *vec, size_t i);

void *my_vec_emplace(my_vec_t *vec);
bool my_vec_remove_fast(my_vec_t *vec, size_t index);
bool my_vec_reserve(my_vec_t *vec, size_t min_capacity);

#endif
