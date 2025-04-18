/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** factory_hover
*/

#ifndef INCLUDED_FACTORY_HOVER_H
    #define INCLUDED_FACTORY_HOVER_H
    #include "factory.h"

typedef struct {
    char *mouse_on;
    char *mouse_off;
} hover_action_t;

entity_factory_t factory_hover(char *mouse_on, char *mouse_off);

#endif
