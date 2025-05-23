/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "map.h"
#include "interactions.h"
#include <SFML/System.h>

void door_interaction(engine_t *engine, sfVector2i pos)
{
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;

    map->map[pos.y][pos.x].type = NONE;
}
