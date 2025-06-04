/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "my.h"
#include <stdlib.h>
#include <string.h>

void *alloc_struct(const sized_ptr_t *ptr)
{
    void *st = malloc(ptr->size);

    memcpy(st, ptr->ptr, ptr->size);
    return st;
}
