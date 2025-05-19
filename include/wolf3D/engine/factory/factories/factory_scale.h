/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** factory_scale
*/

#ifndef INCLUDED_FACTORY_SCALE_H
    #define INCLUDED_FACTORY_SCALE_H
    #include "factory.h"

typedef struct {
    sfVector2f scale;
} scale_action_t;

entity_factory_t factory_scale(float x, float y);

#endif
