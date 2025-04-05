/*
** EPITECH PROJECT, 2025
** Nom du projet
** File description:
** Description du projet
*/

#include <stddef.h>
#include "mylist.h"

int my_list_size(linked_list_t const *begin)
{
    int len = 0;

    if (begin == NULL)
        return len;
    while (begin != NULL) {
        len++;
        begin = begin->next;
    }
    return len;
}
