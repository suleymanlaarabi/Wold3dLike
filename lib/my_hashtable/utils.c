/*
** EPITECH PROJECT, 2024
** secured
** File description:
** c utils
*/

#include <stdbool.h>
#include "include/hashtable.h"

bool secure_cmp(char const *s1, char const *s2)
{
    for (int i = 0; s1[i] != '\0'; i++)
        if (s1[i] != s2[i])
            return false;
    return true;
}

double secured_pow(double n, double p)
{
    double old = n;

    if (p == 0)
        return 1;
    if (p < 0)
        return 0;
    if (p > 0)
        p--;
    for (; p > 0; p--)
        n *= old;
    if (n > 2147483647) {
        return 0;
    }
    return n;
}
