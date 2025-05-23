/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "enemy.h"
#include "engine.h"
#include "factory.h"
#include "map.h"
#include "factory_circle_shape.h"
#include "entity_kit.h"
#include "my.h"
#include "obj.h"
#include "player.h"
#include "scene_utils.h"
#include "factory_position.h"
#include "factory_sprite.h"
#include "factory_hover.h"
#include "factory_click.h"
#include "interactions.h"
#include "settings.h"
#include "vec.h"
#include "music.h"
#include <SFML/Audio.h>
#include <SFML/Graphics.h>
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

static void game_start(engine_t *engine, NOUSED scene_t *new)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;
    player_state_t *state = get_asset(engine, "state");
    player_t *player = fetch_player(engine);

    player->renderer.camera.pos = VECF_SPLAT(70);
    state->score = 0;
    sfRenderWindow_setMouseCursorVisible(engine->window, sfFalse);
    sfRenderWindow_setMouseCursorGrabbed(engine->window, sfFalse);
    sfMusic_stop(GET_SOUND(engine, menu_music));
    play_music_without_interup(GET_SOUND(engine, game_music),
    set->music_volume);
}

static void game_exit(engine_t *engine, NOUSED scene_t *new)
{
    FILE *f = fopen("./state.conf", "wb");
    player_state_t *state = get_asset(engine, "state");

    state->score = 0;
    if (f) {
        fwrite(state, sizeof(player_state_t), 1, f);
        fclose(f);
    }
    sfMusic_stop(GET_SOUND(engine, game_music));
    sfRenderWindow_setMouseCursorVisible(engine->window, sfTrue);
    sfRenderWindow_setMouseCursorGrabbed(engine->window, sfTrue);
    engine->sub_scene = NULL;
}

void spaw_prebuild_entities(
    engine_t *engine,
    scene_t *new,
    player_inventory_t *inventory
)
{
    create_player_view_entity(engine, new);
    create_minimap(engine, new);
    create_player_ammo_entity(new, engine);
    player_life_entity(new, engine, inventory);
    add_map_xy_entity(engine, new);
    add_state_display(engine, new);
    obj_from_sprite_player(engine,
        "heart", VECF(200, 200),
        health_interaction
    );
    obj_from_sprite_player(engine,
        "key", VECF(500, 250),
        key_interaction
    )->scale = 13.;
}

static void spawn_ui(engine_t *engine, scene_t *new)
{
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
}

static void toggle_sub_settings(engine_t *engine)
{
    if (engine->sub_scene) {
        sfRenderWindow_setMouseCursorVisible(engine->window, sfFalse);
        sfRenderWindow_setMouseCursorGrabbed(engine->window, sfFalse);
        engine->sub_scene = NULL;
        fetch_player(engine)->move_enabled = true;
        sfMouse_setPositionRenderWindow(
            VECI(MOUSE_WIDTH, MOUSE_HEIGHT),
            engine->window
        );
    } else {
        engine->sub_scene = GET(engine->scenes, "inventory");
        sfRenderWindow_setMouseCursorVisible(engine->window, sfTrue);
        sfRenderWindow_setMouseCursorGrabbed(engine->window, sfTrue);
        fetch_player(engine)->move_enabled = false;
    }
}

void spawn_enemy_spawner(engine_t *engine, scene_t *new)
{
    enemy_spawner_t spawner1 = {
        .duration = 5,
        .elapsed_time = 5,
        .enemy = enemy1,
        .count = 80
    };

    add_enemy_spawner(engine, new, &spawner1);
    spawner1.enemy.pos = VECF_SPLAT(400);
    spawner1.duration = 7;
    add_enemy_spawner(engine, new, &spawner1);
}

void game(engine_t *engine, scene_t *new)
{
    entity_t *pentity = create_player_entity(engine, new);

    new->start = game_start;
    new->exit = game_exit;
    spaw_prebuild_entities(
        engine, new,
        &((player_t *) pentity->data)->inventory
    );
    spawn_ui(engine, new);
    add_enemy_manager(engine, new);
    add_event(new, sfKeyEscape, (void *) change_scene_event, "menu");
    add_enemy(fetch_enemies(engine), new, &enemy1, engine);
    spawn_enemy_spawner(engine, new);
    add_event(new, sfKeyP, toggle_sub_settings, NULL);
}
