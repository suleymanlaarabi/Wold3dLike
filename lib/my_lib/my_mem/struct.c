/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "my.h"
#include <stdlib.h>
#include <string.h>

void *alloc_struct(sized_ptr_t *ptr)
{
    void *st = malloc(ptr->size);

    mempcpy(st, ptr->ptr, ptr->size);
    return st;
}
