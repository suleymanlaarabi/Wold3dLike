/*
** EPITECH PROJECT, 2025
** secured
** File description:
** hastable source file
*/

#include "hashtable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void clear_hashtable(hashtable_t *table)
{
    hashelement_t *temp = NULL;

    for (uint i = 0; i < table->len; i++)
        while (table->array[i] != NULL) {
            free(table->array[i]->data);
            temp = table->array[i];
            table->array[i] = table->array[i]->next;
            free(temp);
        }
    free(table->array);
    free(table);
}

static __inline__ hashtable_t *clear_intermediary(
    hashtable_t *table,
    void (*clear)(void *),
    int i
)
{
    hashelement_t *temp = NULL;

    while (table->array[i] != NULL) {
        if (clear != NULL) {
            clear(table->array[i]->data);
        }
        temp = table->array[i];
        table->array[i] = table->array[i]->next;
        free(temp);
    }
    return table;
}

void clear_hashtable_custom(hashtable_t *table, void (*clear)(void *))
{
    for (uint i = 0; i < table->len; i++)
        clear_intermediary(table, clear, i);
    free(table->array);
    free(table);
}

void delete_hashtable(hashtable_t *ht)
{
    clear_hashtable_custom(ht, NULL);
}
