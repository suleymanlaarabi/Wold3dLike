/*
** EPITECH PROJECT, 2025
** wolf
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "hashtable.h"
#include "vec.h"
#include "entity_utils.h"
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/System/Vector2.h>
#include <stdio.h>
#include <string.h>

void close_window_on_click(engine_t *engine)
{
    sfRenderWindow_close(engine->window);
}

void change_scene_on_click(engine_t *engine,
    NOUSED entity_t *entity,
    char *data)
{
    engine->current_scene = GET(engine->scenes, data);
}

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

void menu(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new, factory_sprite("background"),
        factory_position(960, 540)
    );
    FACTORY(engine, new, factory_sprite("StartButton"),
        factory_position(300, 875),
        factory_hover("StartButtonHover", "StartButton"),
        factory_click((click_func_t)change_scene_on_click, "game"),
        factory_bouncing()
    );
    FACTORY(engine, new, factory_sprite("SettingsButton"),
        factory_position(579, 877),
        factory_hover("SettingsButtonHover", "SettingsButton"),
        factory_bouncing()
    );
    FACTORY(engine, new, factory_sprite("QuitButton"),
        factory_position(1813, 105),
        factory_hover("QuitButtonHover", "QuitButton"),
        factory_click((void *)close_window_on_click, NULL),
        factory_bouncing()
    );
}
