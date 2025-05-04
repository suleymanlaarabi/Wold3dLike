/*
** EPITECH PROJECT, 2025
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

int **dup_int_array(int **array, int len_y, int len_x)
{
    int **new = malloc(sizeof(int *) * len_y);

    for (int i = 0; i < len_y; i++) {
        new[i] = malloc(sizeof(int) * len_x);
        for (int x = 0; x < len_x; x++) {
            new[i][x] = array[i][x];
        }
    }
    return new;
}
