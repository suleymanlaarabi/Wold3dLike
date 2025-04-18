/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Audio/Music.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <SFML/Window/Keyboard.h>
#include <SFML/Window/Mouse.h>
#include <math.h>
#include "factory_tiles_animation.h"
#include "factory_update.h"
#include "factory_position.h"
#include "sprite_features.h"
#include "factory_sprite.h"
#include "engine.h"
#include "my.h"

#define SPEED 5.
#define AMPL 10.

static void update_gun_pos(float delta_time, sfSprite *sprite)
{
    static float y = 0;

    y += delta_time * SPEED;
    sfSprite_setPosition(sprite, VECF(775, 600 + (sinf(y) * AMPL)));
}

static void player_view_update(
    NOUSED engine_t *engine,
    entity_t *entity
)
{
    update_gun_pos(engine->delta_time, entity->element.sprite);
    if (engine->mouse_left) {
        set_entity_transition(entity, &(transition_t) {
            .duration = 0.05,
            .start = 0,
            .end = 4,
            .loop = false,
        });
        sfMusic_stop(GET_SOUND(engine, gun_shot));
        sfMusic_play(GET_SOUND(engine, gun_shot));
    }
}

entity_t *create_player_view_entity(
    engine_t *engine,
    scene_t *scene
)
{
    entity_t *entity = FACTORY(engine, scene,
        factory_sprite("gun"),
        factory_position(775, 600, 0),
        factory_update(player_view_update),
        factory_tiles_animation(&(sprite_sheet_animation_t) {
            .transition = {0},
            .layout = {
                .size = {.x = 1550, .y = 1550},
                .cols = 4,
                .rows = 1,
                .padding = {0}
            },
            .index = 0
        })
    );

    return entity;
}
