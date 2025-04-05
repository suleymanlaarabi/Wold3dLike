/*
** EPITECH PROJECT, 2025
** Nom du projet
** File description:
** Description du projet
*/

#ifndef __LIB_MY_FUNC__
    #define __LIB_MY_FUNC__
    #include <sys/types.h>
    #define ADD_FUNC(num, ...) void (*func##num##_t) (__VA_ARGS__)
    #define ARG(n) func->args[n]
    #define CALL(n, ...) func->func##n##_t(__VA_ARGS__)
    #define CASE(n, ...) case n: CALL(n, __VA_ARGS__)

typedef struct {
    u_char number;
    void **args;
    union {
        ADD_FUNC(1, void *);
        ADD_FUNC(2, void *, void *);
        ADD_FUNC(3, void *, void *, void *);
        ADD_FUNC(4, void *, void *, void *, void *);
    };
} func_t;

void call_func(func_t *func);

func_t *create_func(void *func, ...);

#endif
