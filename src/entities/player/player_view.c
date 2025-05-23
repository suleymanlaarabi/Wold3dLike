/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Audio/Music.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <SFML/Window/Keyboard.h>
#include <math.h>
#include "factory.h"
#include "factory_map.h"
#include "hashtable.h"
#include "player.h"
#include "factory_tiles_animation.h"
#include "factory_update.h"
#include "factory_position.h"
#include "settings.h"
#include "sprite_features.h"
#include "factory_sprite.h"
#include "engine.h"
#include "my.h"
#include "sprite_sheet.h"
#include "vec.h"

static void update_gun_pos(engine_t *engine, sfSprite *sprite, sfVector2f pos)
{
    static float y = 0;

    if (!(sfKeyboard_isKeyPressed(sfKeyZ) || sfKeyboard_isKeyPressed(sfKeyS)))
        return;
    y += engine->delta_time * SPEED;
    sfSprite_setPosition(sprite, VECF(pos.x, pos.y + (sinf(y) * AMPL)));
}

static void player_view_update(
    NOUSED engine_t *engine,
    entity_t *entity
)
{
    transition_t transition;
    settings_t *set = get_mapped_entity(engine, "settings")->data;
    gun_t *current_gun = (void *) get_current_gun_from_engine(engine);

    update_gun_pos(engine, entity->element.sprite, current_gun->pos);
    if (engine->mouse_left && current_gun->munitions > 0) {
        transition = (transition_t) {
            .duration = 0.05,
            .start = 0,
            .end = 4,
            .loop = false,
        };
        current_gun->munitions -= 1;
        set_entity_transition(entity, &transition);
        sfMusic_setVolume(GET_SOUND(engine, gun_shot),
        set->sound_effect_volume);
        set_entity_transition(entity, &current_gun->sprite_sheet.transition);
        sfMusic_stop(GET_SOUND(engine, gun_shot));
        sfMusic_play(GET_SOUND(engine, gun_shot));
    }
}

static void update_player_gun(
    engine_t *engine
)
{
    entity_t *gun_entity = get_mapped_entity(engine, "player_gun");
    player_t *player = get_mapped_entity(engine, "player")->data;
    const gun_t *current_gun = NULL;
    sprite_sheet_animation_t *atlas = get_mapped_feature(
        gun_entity, TILED_SPRITE
    )->data;

    player->inventory.current_gun += 1;
    if (player->inventory.current_gun >= player->inventory.guns.length)
        player->inventory.current_gun = 0;
    current_gun = get_current_gun(player);
    *atlas = current_gun->sprite_sheet;
    atlas->transition = (transition_t) {0};
    sfSprite_setTexture(gun_entity->element.sprite,
        GET(engine->asset_server.textures, current_gun->texture),
        sfTrue);
    sfSprite_setPosition(gun_entity->element.sprite, current_gun->pos);
    sfSprite_setScale(gun_entity->element.sprite, current_gun->scale);
    set_sprite_layout(gun_entity->element.sprite, &atlas->layout, 0);
}

entity_t *create_player_view_entity(
    engine_t *engine,
    scene_t *scene
)
{
    sprite_sheet_animation_t sheet = { .transition = {0},
        .layout = {
            .size = VECF(1550, 1550),
            .cols = 5,
            .rows = 1,
            .padding = {0}
        }, .index = 0
    };
    entity_t *entity = FACTORY(engine, scene,
        factory_sprite("gun"),
        factory_position(775, 600, 0),
        factory_update(player_view_update),
        factory_tiles_animation(&sheet),
        factory_map("player_gun")
    );

    add_event(scene, sfKeyC, update_player_gun, NULL);
    return entity;
}
