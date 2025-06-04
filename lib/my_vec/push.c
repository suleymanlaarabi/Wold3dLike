/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "vec.h"
#include <stdarg.h>

void my_vec_push_all(my_vec_t *vec, ...)
{
    void *el = NULL;
    va_list list;

    va_start(list, vec);
    el = va_arg(list, void *);
    while (el != NULL) {
        my_vec_push(vec, el);
        el = va_arg(list, void *);
    }
    va_end(list);
}
