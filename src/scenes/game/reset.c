/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "enemy.h"
#include "player.h"

void reset_game(engine_t *engine)
{
    player_t *player = fetch_player(engine);
    player_state_t *state = get_asset(engine, "state");
    my_vec_t *enemies = fetch_enemies(engine);

    player->inventory.life = 5;
    enemies->length = 0;
    state->score = 0;
    if (state->score > state->best_score) {
        state->best_score = state->score;
    }
    spawn_enemy_spawner(engine, GET(engine->scenes, "game"));
}
