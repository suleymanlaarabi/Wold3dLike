/*
** EPITECH PROJECT, 2025
** secured
** File description:
** hastable source file
*/

#include "hashlist.h"
#include "hashtable.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <my.h>

static __inline__ void *get(hashelement_t *list, uint32_t hash_value)
{
    while (list != NULL) {
        if (hash_value == list->key)
            return list->data;
        list = list->next;
    }
    return NULL;
}

uint32_t ht_insert(
    hashtable_t *ht,
    const char *key,
    void *value
)
{
    uint32_t hash_value = 0;

    if (ht == NULL)
        return 84;
    if (key == NULL)
        return 84;
    if (value == NULL)
        return 84;
    hash_value = hash(key, ht->len);
    add(&ht->array[hash_value % ht->len], hash_value, value);
    return 0;
}

char *ht_search(hashtable_t *ht, char *key)
{
    uint32_t hash_value = 0;

    if (ht == NULL)
        return NULL;
    if (key == NULL)
        return NULL;
    hash_value = hash(key, ht->len);
    return get(ht->array[hash_value % ht->len], hash_value);
}

void *ht_get(hashtable_t *ht, char *key)
{
    uint32_t hash_value = hash(key, ht->len);

    if (ht == NULL)
        return NULL;
    if (key == NULL)
        return NULL;
    return get(ht->array[hash_value % ht->len], hash_value);
}

uint32_t ht_delete(hashtable_t *ht, char *key)
{
    uint32_t hash_value = 0;

    if (ht == NULL)
        return 84;
    if (key == NULL)
        return 84;
    hash_value = hash(key, ht->len);
    ht->array[hash_value % ht->len] = NULL;
    return 0;
}
