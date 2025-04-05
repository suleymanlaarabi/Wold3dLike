/*
** EPITECH PROJECT, 2024
** Nom du projet
** File description:
** Description du projet
*/

#include "../include/my.h"
#include <stddef.h>

short detect_alphanum(char c)
{
    return ((c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9'));
}

static int word_to_next_notalpha(char const *str)
{
    int i = 0;

    while (str[i] != '\0' && detect_alphanum(str[i]) == 1)
        i++;
    return i;
}

int count_word(char const *str)
{
    int len = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != '\0' && detect_alphanum(str[i]) == 1) {
            i += word_to_next_notalpha(&str[i]) - 1;
            len++;
        } else {
            continue;
        }
    }
    return len;
}
