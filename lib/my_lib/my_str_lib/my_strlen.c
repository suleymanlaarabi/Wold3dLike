/*
** EPITECH PROJECT, 2024
** Nom du projet
** File description:
** Description du projet
*/

#include "../include/my.h"

int my_strlen(char const *str)
{
    int i = 0;

    while (str[i] != '\0') {
        i++;
    }
    return i;
}

int len_to(char const *str, char c)
{
    int i = 0;

    while (str[i] != '\0' && str[i] != c) {
        i++;
    }
    return i;
}

int line_len(char const *str)
{
    int i = 0;

    while (str[i] != '\n' && str[i] != '\0') {
        i++;
    }
    return i;
}
