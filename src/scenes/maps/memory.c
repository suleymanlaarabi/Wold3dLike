/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "scene.h"

void free_all_maps(map_file_t *array, uint len)
{
    for (uint i = 0; i < len; i++) {
        if (array[i].map->name)
            free(array[i].map->name);
        if (array[i].name)
            free(array[i].name);
        free_wolf_map(array[i].map);
    }
}

void free_list_maps(my_vec_t *maps)
{
    free_all_maps(maps->data, maps->length);
    my_vec_free_allocated(maps);
}
