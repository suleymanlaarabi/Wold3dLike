/*
** EPITECH PROJECT, 2025
** wolf
** File description:
** source file
*/

#include "engine.h"
#include "factory_sprite.h"
#include "factory_bouncing.h"
#include "factory_click.h"
#include "factory_hover.h"
#include "factory_position.h"
#include "hashtable.h"
#include "vec.h"
#include "entity_utils.h"
#include "scene_utils.h"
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
    FACTORY(engine, new, factory_sprite("StartButton"),
        factory_position(300, 875, 1),
        factory_hover("StartButtonHover", "StartButton"),
        factory_click((click_func_t)change_scene_on_click, "game"),
        factory_bouncing(100.0)
    );
    FACTORY(engine, new, factory_sprite("QuitButton"),
        factory_position(1813, 105, 1),
        factory_hover("QuitButtonHover", "QuitButton"),
        factory_click((void *)close_window_on_click, NULL),
        factory_bouncing(1.04)
    );
}

void menu(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new, factory_sprite("background"),
        factory_position(960, 540, 1)
    );
    FACTORY(engine, new, factory_sprite("StartButton"),
        factory_position(875, 875, 1),
        factory_hover("StartButtonHover", "StartButton"),
        factory_click((click_func_t)change_scene_on_click, "editmap"),
        factory_bouncing(100.0)
    );
    FACTORY(engine, new, factory_sprite("SettingsButton"),
        factory_position(579, 877, 1),
        factory_hover("SettingsButtonHover", "SettingsButton"),
        factory_bouncing(1.04)
    );
    init_start_and_quit_button(engine, new);
}
