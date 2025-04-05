/*
** EPITECH PROJECT, 2024
** my_realloc
** File description:
** my_realloc source file
*/

#include <stdlib.h>
#include "../include/my_mem.h"

void *my_realloc(void *buf, size_t old_len, size_t length)
{
    void *new_buf = malloc(length);

    my_memcpy(new_buf, buf, old_len);
    return new_buf;
}
