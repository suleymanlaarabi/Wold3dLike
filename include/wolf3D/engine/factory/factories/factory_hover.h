/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** factory_hover
*/

#ifndef INCLUDED_FACTORY_HOVER_H
    #define INCLUDED_FACTORY_HOVER_H
    #include "factory.h"
    #include "ui_features.h"

typedef struct {
    char *mouse_on;
    char *mouse_off;
} hover_action_t;

typedef struct {
    on_action_t mouse_on;
    on_action_t mouse_off;
} hover_func_action_t;

entity_factory_t factory_hover(char *mouse_on, char *mouse_off);
entity_factory_t factory_hover_func(on_action_t mouse_on,
    on_action_t mouse_off);

#endif
