/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "map.h"
#include "entity_kit.h"
#include "scene_utils.h"
#include "factory_position.h"
#include "factory_sprite.h"
#include "factory_hover.h"
#include "factory_click.h"
#include <string.h>

static void game_start(void)
{
}

void game(engine_t *engine, scene_t *new)
{
    entity_t *map_xyentity = create_entity(
        my_vec_emplace(&new->entities), NULL
    );

    create_player_entity(engine, new);
    create_player_view_entity(engine, new);
    create_minimap(engine, new);
    ADD_EVENT(new, sfKeyEscape, {
        .func = (void *) change_scene_event,
        .data = "menu"
    });
    new->start = (void *) game_start;
    FACTORY(engine, new, factory_sprite("QuitButton"),
        factory_position(85, 85, 0),
        factory_hover("QuitButtonHover", "QuitButton"),
        factory_click((click_func_t) change_scene_on_click, "menu")
    );
    map_xyentity->data = read_map("./map.wtf");
    map_entity(engine, map_xyentity, "map");
    map_xyentity->free_func = (void *) free_wolf_map;
}
