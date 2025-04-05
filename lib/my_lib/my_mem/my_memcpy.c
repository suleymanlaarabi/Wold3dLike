/*
** EPITECH PROJECT, 2024
** my_realloc
** File description:
** my_realloc source file
*/

#include <stdlib.h>
#include "../include/my_mem.h"

void *my_memcpy(void *dest, const void *src, size_t size)
{
    char *d = dest;
    const char *s = src;

    while (size) {
        *d = *s;
        d++;
        s++;
        size--;
    }
    return dest;
}
