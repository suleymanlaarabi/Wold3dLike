/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "enemy.h"

my_vec_t *fetch_enemies(engine_t *engine)
{
    return get_mapped_entity(engine, "enemies")->data;
}
