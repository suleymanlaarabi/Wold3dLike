/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "factory.h"
#include "factory_position.h"
#include "factory_sprite.h"

prefab_t sprite_prefab(
    float x,
    float y,
    char *asset
)
{
    return PREFAB(
        factory_sprite(asset),
        factory_position(x, y, 1)
    );
}
