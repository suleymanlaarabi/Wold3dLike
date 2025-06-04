/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"

wolf_map_t *generate_map_random(uint size)
{
    wolf_map_t *new_map = alloc_map(size, "Generated Map");

    generate_walls_and_doors(new_map, size);
    place_door_rand(new_map, size);
    return new_map;
}
