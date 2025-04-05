/*
** EPITECH PROJECT, 2024
** secured
** File description:
** hash_list source file
*/

#include "hashlist.h"
#include <stdio.h>
#include <stdlib.h>

char *sec_dup(char *d)
{
    int len = 0;
    char *new = NULL;

    for (; d[len] != '\0'; len++);
    new = malloc(sizeof(char) * (len + 1));
    for (int i = 0; i < len; i++)
        new[i] = d[i];
    new[len] = '\0';
    return new;
}

hashelement_t *push_element(
    hashelement_t *list,
    uint32_t hash_value,
    void *data
)
{
    hashelement_t *node = malloc(sizeof(hashelement_t));

    node->next = list;
    node->data = data;
    node->key = hash_value;
    return node;
}

void add(
    hashelement_t **current,
    uint32_t hash_value,
    void *value
)
{
    hashelement_t *list = *current;

    while (list != NULL) {
        if (hash_value == list->key) {
            list->data = value;
            return;
        }
        list = list->next;
    }
    *current = push_element(*current, hash_value, value);
}
