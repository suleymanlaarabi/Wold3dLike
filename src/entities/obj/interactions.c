/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "obj.h"
#include "engine.h"
#include "interactions.h"
#include "player.h"

void health_interaction(engine_t *engine, wolf_obj_t *obj)
{
    player_t *player = fetch_player(engine);

    player->inventory.life += 1.;
    my_vec_remove_fastp(&player->objs, obj);
}

void key_interaction(engine_t *engine, wolf_obj_t *obj)
{
    player_t *player = fetch_player(engine);

    player->inventory.has_key = true;
    my_vec_remove_fastp(&player->objs, obj);
}
