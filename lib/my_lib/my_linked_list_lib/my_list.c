/*
** EPITECH PROJECT, 2024
** Nom du projet
** File description:
** Description du projet
*/

#include "../include/mylist.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>

linked_list_t *create_all(linked_list_t *empty, ...)
{
    linked_list_t *list = empty;
    void *temp = NULL;
    va_list args;

    va_start(args, empty);
    temp = va_arg(args, void *);
    while (temp != NULL) {
        list = push_front(list, temp);
        temp = va_arg(args, void *);
    }
    return list;
}
