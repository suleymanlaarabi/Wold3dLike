/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** factory_click
*/

#ifndef INCLUDED_FACTORY_CLICK_H
    #define INCLUDED_FACTORY_CLICK_H
    #include "factory.h"
    #define CLICK(func) factory_click(func, NULL)

typedef void (*click_func_t) (engine_t *, entity_t *, void *);

entity_factory_t factory_click(void *func, void *data);

#endif
