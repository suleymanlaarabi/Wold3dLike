/*
** EPITECH PROJECT, 2025
** wolf
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "prefab.h"
#include "factory_bouncing.h"
#include "factory_click.h"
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
        button_prefab(VECF(1250, 875), "StartButton", "StartButtonHover"),
        factory_click(change_scene_on_click, "game"),
        factory_bouncing(100.0)
    );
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
    FACTORY(engine, new,
        button_prefab(VECF(970, 875), "MapButton", "MapButtonHover"),
        factory_click(change_scene_on_click, "maps"),
        factory_bouncing(100.0)
    );
    FACTORY(engine, new,
        button_prefab(VECF(579, 877), "SettingsButton", "SettingsButtonHover"),
        factory_bouncing(1.04)
    );
    init_start_and_quit_button(engine, new);
}
