/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "player.h"

const gun_t *get_current_gun(player_t *player)
{
    return my_vec_get(&player->inventory.guns, player->inventory.current_gun);
}

const gun_t *get_current_gun_from_engine(engine_t *engine)
{
    return get_current_gun(get_mapped_entity(engine, "player")->data);
}
