/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** win_screen
*/

#include "enemy.h"
#include "engine.h"
#include "factory.h"
#include "factory_bouncing.h"
#include "factory_click.h"
#include "player.h"
#include "prefab.h"
#include "scene_utils.h"
#include "settings.h"
#include <SFML/Audio/Music.h>
#include <SFML/Audio/Types.h>

static void win_screen_start(engine_t *engine)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    sfMusic_stop(GET_SOUND(engine, game_music));
    sfMusic_setVolume(GET_SOUND(engine, win_music), set->music_volume);
    sfMusic_play(GET_SOUND(engine, win_music));
}

static void exit_win_screen(engine_t *engine)
{
    player_t *player = fetch_player(engine);
    player_state_t *state = get_asset(engine, "state");
    my_vec_t *enemies = fetch_enemies(engine);

    sfMusic_stop(GET_SOUND(engine, win_music));
    player->inventory.life = 5;
    enemies->length = 0;
    state->score = 0;
    if (state->score > state->best_score) {
        state->best_score = state->score;
    }
}

void win_screen(engine_t *engine, scene_t *new)
{
    new->start = (void *)win_screen_start;
    new->exit = (void *)exit_win_screen;
    FACTORY(engine, new,
        sprite_prefab(960, 540, "win_game")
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
