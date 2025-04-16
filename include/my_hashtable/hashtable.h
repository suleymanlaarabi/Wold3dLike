/*
** EPITECH PROJECT, 2025
** secured
** File description:
** hastable header file
*/

#ifndef MY_HASHTABLE_H
    #define MY_HASHTABLE_H
    #include <stdbool.h>
    #include <stddef.h>
    #include "hashlist.h"
    #include <stdint.h>
    #define EL(x, y) &((obj_t) {x, y})
    #define INSERT_ALL(t, ...) add_objs(t, __VA_ARGS__, NULL)
    #define GET(t, key) ht_get(t, key)
    #define GETT(type, t, key) ((type *) ht_get(t, key))
    #define OB(type, ...) &((type){ __VA_ARGS__ })
    #define INIT_TABLE(key) hashtable_t *key = new_hashtable(&hash, 400)
    #define CLEAR_TABLE(table) clear_hashtable_custom(table, NULL)
    #define TABLE(n, ...) hashtable_t *n = init_table(400, __VA_ARGS__, NULL)

typedef uint32_t (*hashfunction_t)(const char *, uint32_t);

typedef struct hashtable_s {
    uint32_t len;
    hashelement_t **array;
    hashfunction_t hash_function;
} hashtable_t;

typedef struct {
    char *key;
    void *value;
} obj_t;

uint32_t hash(const char *key, uint32_t len);
hashtable_t *new_hashtable(
    uint32_t (*hash)(const char *, uint32_t),
    uint32_t len
);
void delete_hashtable(hashtable_t *ht);
uint32_t ht_insert(hashtable_t *ht, const char *key, void *value);
uint32_t ht_delete(hashtable_t *ht, char *key);
char *ht_search(hashtable_t *ht, char *key);
void *ht_get(hashtable_t *ht, char *key);
void ht_dump(hashtable_t *ht);
double secured_pow(double n, double p);
void clear_hashtable_custom(hashtable_t *table, void (*clear)(void *));
void clear_hashtable(hashtable_t *table);
void add_objs(hashtable_t *table, ...);
hashtable_t *init_table(uint32_t size, ...);

#endif /* HASHTABLE_H */
