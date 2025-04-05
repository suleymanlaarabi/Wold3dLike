/*
** EPITECH PROJECT, 2024
** my_lib
** File description:
** my_lib source file
*/

#include "../include/my.h"
#include <stddef.h>
#include <sys/types.h>

static uint count_left_space(const char *str)
{
    uint i = 0;

    while (str[i] != '\0' && my_isspace(str[i]))
        i++;
    return i;
}

static uint count_right_space(const char *str)
{
    uint len = my_strlen(str) - 1;
    uint i = 0;

    while (str[i] != '\0' && my_isspace(str[len])) {
        i++;
        len--;
    }
    return i;
}

static bool has_alpha(const char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (!my_isspace(str[i]))
            return true;
    return false;
}

char *my_trim_str(const char *str)
{
    uint left_space = 0;
    uint right_space = 0;
    uint str_len = my_strlen(str);
    uint new_size = str_len - left_space - right_space;
    char *new_str = NULL;

    if (!has_alpha(str))
        return NULL;
    left_space = count_left_space(str);
    right_space = count_right_space(str);
    new_size = str_len - left_space - right_space;
    new_str = aloc_fill_str(new_size + 1);
    for (uint i = 0; i < new_size; left_space++) {
        new_str[i] = str[left_space];
        i++;
    }
    return new_str;
}
