/*
** EPITECH PROJECT, 2025
** Nom du projet
** File description:
** Description du projet
*/

#include <stdlib.h>
#include "my.h"

char *aloc_fill_str(uint len)
{
    char *str = malloc(sizeof(char) * len);

    for (uint i = 0; i < len; i++)
        str[i] = '\0';
    return str;
}
