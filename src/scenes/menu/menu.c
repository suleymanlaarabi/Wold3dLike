/*
** EPITECH PROJECT, 2025
** wolf
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "factory_hover.h"
#include "factory_position.h"
#include "factory_sprite.h"
#include "my.h"
#include "prefab.h"
#include "factory_bouncing.h"
#include "factory_click.h"
#include "hashtable.h"
#include "settings.h"
#include "vec.h"
#include "entity_utils.h"
#include "scene_utils.h"
#include "music.h"
#include <SFML/Audio/Music.h>
#include <SFML/Audio/Types.h>
#include <SFML/Graphics.h>
#include <string.h>


entity_t *entity_sprite_with_position(
    engine_t *engine,
    scene_t *scene,
    const char *texture_key,
    sfVector2f pos
)
{
    entity_t *entity = create_sprite_entity(
        my_vec_emplace(&scene->entities),
        ht_get(engine->asset_server.textures, (char *) texture_key),
        NULL
    );

    set_position(entity, pos);
    return entity;
}

void init_start_and_quit_button(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new,
        button_prefab(VECF(300, 875), "StartButton", "StartButtonHover"),
        factory_click(change_scene_on_click, "game"),
        factory_bouncing(100.0)
    );
    FACTORY(engine, new,
        button_prefab(VECF(1813, 105), "QuitButton", "QuitButtonHover"),
        CLICK(close_window_on_click),
        factory_bouncing(1.04)
    );
    FACTORY(engine, new,
        button_prefab(VECF(1175, 875), "Online", "OnlineHover"),
        factory_click(change_scene_on_click, "game"),
        factory_bouncing(100.0)
    );
}

static void setting_and_map_buton(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new, factory_sprite("SettingsButton"),
        factory_position(579, 877, 1),
        factory_hover("SettingsButtonHover", "SettingsButton"),
        factory_click((click_func_t)change_scene_on_click, "settings"),
        factory_bouncing(1.04)
    );
    FACTORY(engine, new,
        button_prefab(VECF(970, 875), "MapSelector", "MapSelectorHover"),
        factory_click(change_scene_on_click, "maps"),
        factory_bouncing(100.0)
    );
}

static void start_music_menu(engine_t *engine, NOUSED scene_t *new)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    play_music_without_interup(GET_SOUND(engine, menu_music),
    set->music_volume);
}

static void stop_music_menu(engine_t *engine, NOUSED scene_t *new)
{
    sfMusic_pause(GET_SOUND(engine, menu_music));
}

void menu(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new,
        sprite_prefab(960, 540, "background")
    );
    FACTORY(engine, new,
        button_prefab(VECF(780, 875), "MapButton", "MapButtonHover"),
        factory_click(change_scene_on_click, "editmap"),
        factory_bouncing(100.0)
    );
    init_set(engine, new);
    init_start_and_quit_button(engine, new);
    setting_and_map_buton(engine, new);
    new->start = start_music_menu;
    new->exit = stop_music_menu;
}
