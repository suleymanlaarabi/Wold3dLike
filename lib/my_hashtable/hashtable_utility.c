/*
** EPITECH PROJECT, 2024
** secured
** File description:
** hastable source file
*/

#include "include/hashtable.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

hashtable_t *new_hashtable(
    uint32_t (*hash)(const char *, uint32_t),
    uint32_t len
)
{
    hashtable_t *table = malloc(sizeof(hashtable_t));

    if (table == NULL || len < 1)
        return NULL;
    table->len = len;
    table->array = malloc(sizeof(void *) * len);
    table->hash_function = hash;
    for (uint32_t i = 0; i < len; i++)
        table->array[i] = NULL;
    return table;
}

void add_objs(hashtable_t *table, ...)
{
    va_list args;
    obj_t *obj = NULL;

    va_start(args, table);
    obj = va_arg(args, obj_t *);
    while (obj != NULL) {
        ht_insert(table, obj->key, obj->value);
        obj = va_arg(args, obj_t *);
    }
    va_end(args);
}

hashtable_t *init_table(uint32_t size, ...)
{
    hashtable_t *table = new_hashtable(&hash, size);
    va_list args;
    obj_t *obj = NULL;

    va_start(args, size);
    obj = va_arg(args, obj_t *);
    while (obj != NULL) {
        ht_insert(table, obj->key, obj->value);
        obj = va_arg(args, obj_t *);
    }
    va_end(args);
    return table;
}
