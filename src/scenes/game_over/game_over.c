/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** game_over
*/

#include "engine.h"
#include "factory.h"
#include "factory_bouncing.h"
#include "factory_click.h"
#include "prefab.h"
#include "scene_utils.h"
#include "player.h"
#include "settings.h"
#include "enemy.h"
#include <SFML/Audio/Music.h>
#include <SFML/Audio/Types.h>

static void game_over_start(engine_t *engine)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    sfMusic_stop(GET_SOUND(engine, game_music));
    sfMusic_setVolume(GET_SOUND(engine, game_over_music), set->music_volume);
    sfMusic_play(GET_SOUND(engine, game_over_music));
}

static void game_over_exit(engine_t *engine)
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
}

void game_over(engine_t *engine, scene_t *new)
{
    new->start = (void *) game_over_start;
    new->exit = (void *) game_over_exit;
    FACTORY(engine, new,
        sprite_prefab(960, 540, "game_over_bg")
    );
    FACTORY(engine, new,
        button_prefab(VECF(300, 875), "StartButton", "StartButtonHover"),
        factory_click(change_scene_on_click, "game"),
        factory_bouncing(100.0)
    );
    FACTORY(engine, new,
        button_prefab(VECF(550, 875), "QuitButton", "QuitButtonHover"),
        factory_click(change_scene_on_click, "menu"),
        factory_bouncing(1.04)
    );
}
