/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Audio/Music.h>
#include <SFML/Graphics.h>
#include <SFML/System/Vector2.h>
#include <SFML/Window/Keyboard.h>
#include <math.h>
#include "factory.h"
#include "player.h"
#include "factory_tiles_animation.h"
#include "factory_update.h"
#include "factory_position.h"
#include "settings.h"
#include "sprite_features.h"
#include "factory_sprite.h"
#include "engine.h"
#include "my.h"

static void update_gun_pos(engine_t *engine, sfSprite *sprite)
{
    static float y = 0;

    if (!(sfKeyboard_isKeyPressed(sfKeyZ) || sfKeyboard_isKeyPressed(sfKeyS)))
        return;
    y += engine->delta_time * SPEED;
    sfSprite_setPosition(sprite, VECF(775, 600 + (sinf(y) * AMPL)));
}

static void player_view_update(
    NOUSED engine_t *engine,
    entity_t *entity
)
{
    transition_t transition;
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    update_gun_pos(engine, entity->element.sprite);
    if (engine->mouse_left) {
        transition = (transition_t) {
            .duration = 0.05,
            .start = 0,
            .end = 4,
            .loop = false,
        };
        set_entity_transition(entity, &transition);
        sfMusic_setVolume(GET_SOUND(engine, gun_shot),
        set->sound_effect_volume);
        sfMusic_stop(GET_SOUND(engine, gun_shot));
        sfMusic_play(GET_SOUND(engine, gun_shot));
    }
}

entity_t *create_player_view_entity(
    engine_t *engine,
    scene_t *scene
)
{
    sprite_sheet_animation_t sheet = {
        .transition = {0},
        .layout = {
            .size = {.x = 1550, .y = 1550},
            .cols = 5,
            .rows = 1,
            .padding = {0}
        },
        .index = 0
    };
    entity_t *entity = FACTORY(engine, scene,
        factory_sprite("gun"),
        factory_position(775, 600, 0),
        factory_update(player_view_update),
        factory_tiles_animation(&sheet)
    );

    return entity;
}
