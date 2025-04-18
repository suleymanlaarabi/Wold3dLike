/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** factory_position
*/

#ifndef INCLUDED_FACTORY_POSITION_H
    #define INCLUDED_FACTORY_POSITION_H
    #include "factory.h"

typedef struct {
    sfVector2f position;
    bool set_origin;
} position_action_t;

entity_factory_t factory_position(float x, float y, bool set_origin);

#endif
