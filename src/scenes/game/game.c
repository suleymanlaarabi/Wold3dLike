/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "map.h"
#include "factory_circle_shape.h"
#include "entity_kit.h"
#include "my.h"
#include "player.h"
#include "scene_utils.h"
#include "factory_position.h"
#include "factory_sprite.h"
#include "factory_hover.h"
#include "factory_click.h"
#include "settings.h"
#include "vec.h"
#include "music.h"
#include <SFML/Audio/Music.h>
#include <stdio.h>
#include <string.h>

static entity_t *add_map_xy_entity(engine_t *engine, scene_t *scene)
{
    entity_t *entity = create_entity(
        my_vec_emplace(&scene->entities),
        NULL
    );

    entity->data = read_map("./map.wtf");
    entity->free_func = (void *) free_wolf_map;
    map_entity(engine, entity, "map");
    return entity;
}

static void create_game_features(engine_t *engine, scene_t *new)
{
    create_player_view_entity(engine, new);
    create_minimap(engine, new);
    create_player_ammo_entity(new, engine);
}

static void start_music_game(engine_t *engine, NOUSED scene_t *new)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    sfMusic_stop(GET_SOUND(engine, menu_music));
    play_music_without_interup(GET_SOUND(engine, game_music),
    set->music_volume);
}

static void stop_game_music(engine_t *engine, NOUSED scene_t *new)
{
    sfMusic_stop(GET_SOUND(engine, game_music));
}

void game(engine_t *engine, scene_t *new)
{
    entity_t *pentity = create_player_entity(engine, new);

    new->start = start_music_game;
    new->exit = stop_game_music;
    create_game_features(engine, new);
    player_life_entity(new, engine, &((player_t *) pentity->data)->inventory);
    add_event(new, sfKeyEscape, (void *) change_scene_event, "menu");
    SPAWN(engine, new,
        (
            factory_sprite("QuitButton"),
            factory_position(85, 85, 1),
            factory_hover("QuitButtonHover", "QuitButton"),
            factory_click((click_func_t) change_scene_on_click, "menu")
        ),
        (
            factory_circle_shape(4, sfWhite),
            factory_position(WINDOW_WIDTH_DIV_2, WINDOW_HEIGHT_DIV_2, 1)
        )
    );
    add_map_xy_entity(engine, new);
}
