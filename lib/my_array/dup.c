/*
** EPITECH PROJECT, 2024
** array
** File description:
** array source file entry
*/

#include <array.h>
#include <stdlib.h>
#include <my.h>
#include <string.h>

char **dup_str_array(char **array)
{
    int i = 0;
    char **new = NULL;

    for (; array[i] != NULL; i++);
    new = malloc(sizeof(char *) * (i + 1));
    for (int j = 0; array[j] != NULL; j++) {
        new[j] = my_strdup(array[j]);
    }
    new[i] = NULL;
    return new;
}
