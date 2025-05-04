/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "factory.h"
#include "factory_position.h"
#include "factory_sprite.h"
#include "factory_hover.h"

prefab_t button_prefab(
    sfVector2f pos,
    char *start,
    char *end
)
{
    return PREFAB(
        factory_sprite(start),
        factory_position(pos.x, pos.y, 1),
        factory_hover(end, start)
    );
}
