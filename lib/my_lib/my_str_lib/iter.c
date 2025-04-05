/*
** EPITECH PROJECT, 2024
** Iterate on string
** File description:
** Description du projet
*/

#include <stdlib.h>
#include <stddef.h>
#include "../include/my.h"
#include "../include/my_parser_utils.h"

iter_t *create_iter(char *content, char sep)
{
    iter_t *el = malloc(sizeof(iter_t));

    el->index = 0;
    el->content = content;
    el->cur = NULL;
    el->sep = sep;
    return el;
}

bool next_iter(iter_t *iter)
{
    if (iter->cur == NULL) {
        iter->cur = iter->content;
        iter->data = get_cur(iter);
        return true;
    }
    iter->index += 1;
    iter->cur = iter_on(iter->cur, iter->sep);
    free(iter->data);
    if (iter->cur != NULL) {
        iter->data = get_cur(iter);
        return true;
    }
    free(iter->content);
    free(iter);
    return false;
}

int get_iter_len(iter_t *iter)
{
    int len = 0;
    char *temp = iter->content;

    while (temp != NULL) {
        len += 1;
        temp = iter_on(temp, iter->sep);
    }
    return len;
}

// return the pointer after next separator if not return NULL
char *iter_on(char *str, char c)
{
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == c) {
            return (str[i + 1] != '\0') ? &str[i + 1] : NULL;
        }
    }
    return NULL;
}

char *get_cur(iter_t *iter)
{
    return my_strndup(iter->cur, len_to(iter->cur, iter->sep));
}
