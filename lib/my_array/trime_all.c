/*
** EPITECH PROJECT, 2024
** array
** File description:
** array source file entry
*/

#include <array.h>
#include <stdlib.h>
#include <my.h>

char **trime_all(char **array)
{
    char *temp = NULL;

    for (int i = 0; array[i] != NULL; i++) {
        temp = array[i];
        array[i] = my_trim_str(temp);
        free(temp);
    }
    return array;
}
