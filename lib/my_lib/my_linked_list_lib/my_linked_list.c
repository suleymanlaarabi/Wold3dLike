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

linked_list_t *push_back(linked_list_t *list, void *el)
{
    linked_list_t *list_el = malloc(sizeof(linked_list_t));
    linked_list_t *old = list;

    list_el->data = el;
    list_el->next = NULL;
    if (list_is_empty(list))
        return list_el;
    while (list->next != NULL) {
        list = list->next;
    }
    list->next = list_el;
    return old;
}

linked_list_t *push_front(linked_list_t *list, void *el)
{
    linked_list_t *list_el = malloc(sizeof(linked_list_t));

    list_el->data = el;
    list_el->next = list;
    return list_el;
}

short list_is_empty(linked_list_t const *list)
{
    if (list == NULL)
        return 1;
    return 0;
}

linked_list_t *get_list_index(linked_list_t *begin, int index)
{
    int current_index = 0;

    if (list_is_empty(begin))
        return NULL;
    while (begin != NULL) {
        if (current_index == index)
            return begin;
        begin = begin->next;
        current_index++;
    }
    return NULL;
}

linked_list_t *push_all(linked_list_t *list, ...)
{
    void *temp = NULL;
    va_list args;

    va_start(args, list);
    temp = va_arg(args, void *);
    while (temp != NULL) {
        list = push_front(list, temp);
        temp = va_arg(args, void *);
    }
    return list;
}
