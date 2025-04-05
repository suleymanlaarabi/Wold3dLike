/*
** EPITECH PROJECT, 2024
** Free Array
** File description:
** Description du projet
*/

#include <stdlib.h>

void free_array(void **array)
{
    if (array == NULL)
        return;
    for (int i = 0; array[i] != NULL; i++) {
        free(array[i]);
    }
    free(array);
}
