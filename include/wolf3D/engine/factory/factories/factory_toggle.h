/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** factory_click
*/

#ifndef INCLUDED_FACTORY_TOGGLE_H
    #define INCLUDED_FACTORY_TOGGLE_H
    #include "factory.h"

typedef void (*toggle_func_t) (engine_t *, entity_t *, void *);

entity_factory_t factory_toggle(toggle_func_t enable, toggle_func_t disable);

#endif
