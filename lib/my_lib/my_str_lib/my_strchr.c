/*
** EPITECH PROJECT, 2024
** Nom du projet
** File description:
** Description du projet
*/

#include "../include/my.h"

bool my_haschr(const char *s, int c)
{
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] == c)
            return true;
    return false;
}
