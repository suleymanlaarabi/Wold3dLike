/*
** EPITECH PROJECT, 2025
** Nom du projet
** File description:
** Description du projet
*/

#include <stddef.h>
#include "mylist.h"

linked_list_t *my_params_to_list(int ac, char *const *av)
{
    linked_list_t *list = NULL;

    for (int i = 0; i < ac; i++) {
        list = push_front(list, av[i]);
    }
    return list;
}
