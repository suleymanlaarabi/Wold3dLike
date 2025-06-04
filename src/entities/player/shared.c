/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "player.h"

player_t *fetch_player(engine_t *engine)
{
    return get_mapped_entity(engine, "player")->data;
}
