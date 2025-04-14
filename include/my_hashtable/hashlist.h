/*
** EPITECH PROJECT, 2025
** secured
** File description:
** hastable header file
*/

#ifndef MY_HASHLIST_H
    #define MY_HASHLIST_H
    #include <stdbool.h>
    #include <stddef.h>
    #include <stdint.h>

typedef struct hashelement_s {
    void *data;
    uint32_t key;
    struct hashelement_s *next;
} hashelement_t;

void add(
    hashelement_t **current,
    uint32_t hash_value,
    void *value
);
hashelement_t *push_element(
    hashelement_t *list,
    uint32_t hash_value,
    void *data
);

#endif /* HASHLIST_H */
