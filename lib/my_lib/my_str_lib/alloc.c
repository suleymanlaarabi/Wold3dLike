/*
** EPITECH PROJECT, 2024
** Nom du projet
** File description:
** Description du projet
*/

#include "../include/my.h"
#include <stdlib.h>

char *aloc_fill_str(uint len)
{
    char *str = malloc(sizeof(char) * len);

    for (uint i = 0; i < len; i++)
        str[i] = '\0';
    return str;
}
