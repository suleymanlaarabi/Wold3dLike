/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "player.h"

void toggle_flash_light(engine_t *engine)
{
    player_t *player = get_mapped_entity(engine, "player")->data;

    player->inventory.light_enabled = !player->inventory.light_enabled;
}

void increase_flash_light(engine_t *engine)
{
    player_t *player = get_mapped_entity(engine, "player")->data;

    player->inventory.light -= 1.f;
    if (player->inventory.light <= 0.f) {
        player->inventory.light = 13.f;
    }
}
