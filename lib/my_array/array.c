/*
** EPITECH PROJECT, 2025
** array
** File description:
** array source file entry
*/

#include <array.h>
#include <stdlib.h>
#include <my.h>

char **cut_array_str(char **array, uint start, uint end)
{
    char **new = NULL;
    uint i = 0;

    start--;
    i = start;
    new = malloc(sizeof(char *) * (end - start + 1));
    for (; i < end; i++)
        new[i - start] = my_strdup(array[i]);
    new[i - start] = NULL;
    return new;
}

int find_in_array_str(char **array, char *src)
{
    int i = 0;

    for (; array[i] != NULL; i++)
        if (my_strcmp(array[i], src) == 0)
            return i;
    return 0;
}

void print_str_array(char **array)
{
    for (int i = 0; array[i] != NULL; i++) {
        my_putstr(array[i]);
        if (array[i + 1] != NULL) {
            my_putchar(' ');
        }
    }
    my_putchar('\n');
}
