/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** win_screen
*/

#include "engine.h"
#include "factory.h"
#include "factory_bouncing.h"
#include "factory_click.h"
#include "prefab.h"
#include "scene_utils.h"
#include "settings.h"
#include <SFML/Audio/Music.h>
#include <SFML/Audio/Types.h>

static void win_screen_start(engine_t *engine)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    sfMusic_setVolume(GET_SOUND(engine, win_music), set->music_volume);
    sfMusic_play(GET_SOUND(engine, win_music));
}

static void stop_music_exit(engine_t *engine)
{
    sfMusic_stop(GET_SOUND(engine, win_music));
}

void win_screen(engine_t *engine, scene_t *new)
{
    new->start = (void *)win_screen_start;
    new->exit = (void *)stop_music_exit;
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
