/*
** EPITECH PROJECT, 2025
** mini_printf
** File description:
** my_printf
*/

#ifndef INCLUDED_MY_PARSER_UTILS_H
    #define INCLUDED_MY_PARSER_UTILS_H
    #define INIT_ITER(str, sep) iter_t *it = create_iter(str, sep)
    #define READ(path) file_to_str(path)
    #define ITER_FILE(p, sep) iter_t *it = create_iter(READ(p), sep)
    #define ITER next_iter(it)
    #define ITER_LINE(str) INIT_ITER(str, '\n')
    #define DATA it->data
    #define INDEX it->index
    #define LEN get_iter_len(it)
    #include <stdbool.h>

typedef struct {
    char *content;
    char *cur;
    char *data;
    char sep;
    int index;
} iter_t;

iter_t *create_iter(char *content, char sep);
bool next_iter(iter_t *iter);
char *point_after(char const *str, char const *find, int next);
char *get_cur(iter_t *iter);
int get_iter_len(iter_t *iter);
int array_len(void **array);

#endif
