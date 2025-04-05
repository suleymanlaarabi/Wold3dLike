/*
** EPITECH PROJECT, 2024
** func
** File description:
** reflection souce file
*/


#include "../include/myfunc.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

void call_func(func_t *f)
{
    switch (f->number) {
        case 1:
            f->func1_t(f->args[0]);
            break;
        case 2:
            f->func2_t(f->args[0], f->args[1]);
            break;
        case 3:
            f->func3_t(f->args[0], f->args[1], f->args[2]);
            break;
        case 4:
            f->func4_t(f->args[0], f->args[1], f->args[2], f->args[3]);
            break;
    }
}

func_t *create_func(void *first, ...)
{
    func_t *func = malloc(sizeof(func_t));
    void **args = malloc(sizeof(void *) * 8);
    void *el = NULL;
    va_list list;
    int i = 0;

    for (int j = 0; j < 6; j++)
        args[j] = NULL;
    va_start(list, first);
    el = va_arg(list, void *);
    for (; el != NULL; i++) {
        args[i] = el;
        el = va_arg(list, void *);
    }
    va_end(list);
    func->args = args;
    func->func1_t = first;
    func->number = i;
    return func;
}
