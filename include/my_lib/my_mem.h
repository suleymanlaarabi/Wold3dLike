/*
** EPITECH PROJECT, 2025
** my_mem
** File description:
** my_mem header file
*/

#ifndef __MY_MEM__
    #define __MY_MEM__
    #include <sys/types.h>

void *my_memcpy(void *dest, const void *src, size_t len);
void *my_realloc(void *buf, size_t old_len, size_t length);

#endif
