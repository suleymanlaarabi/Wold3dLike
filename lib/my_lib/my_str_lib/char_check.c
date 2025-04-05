/*
** EPITECH PROJECT, 2025
** Nom du projet
** File description:
** Description du projet
*/

#include <stdbool.h>
#include "my.h"

int my_isspace(int c)
{
    return (c == ' ' || c == '\t' || c == '\n' ||
            c == '\v' || c == '\f' || c == '\r');
}
