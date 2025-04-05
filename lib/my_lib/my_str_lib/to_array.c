/*
** EPITECH PROJECT, 2024
** To Array
** File description:
** Description du projet
*/

#include <stdlib.h>
#include <stddef.h>
#include "../include/my.h"
#include "../include/my_parser_utils.h"

char **to_array(char *content, char sep)
{
    char **array = NULL;

    INIT_ITER(my_strdup(content), sep);
    array = malloc(sizeof(char *) * (LEN + 1));
    array[LEN] = NULL;
    while (ITER)
        array[INDEX] = my_strdup(DATA);
    return array;
}

int array_len(void **array)
{
    int i = 0;

    for (; array[i] != NULL; i++);
    return i;
}
