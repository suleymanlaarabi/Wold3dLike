/*
** EPITECH PROJECT, 2024
** array
** File description:
** array source file entry
*/

#include <array.h>

uint array_size(char **array)
{
    uint i = 0;

    for (; array[i] != NULL; i++);
    return i;
}
