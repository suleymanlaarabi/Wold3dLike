/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "entity_kit.h"
#include "factory.h"
#include "factory_bouncing.h"
#include "factory_position.h"
#include "factory_scale.h"
#include "factory_sprite.h"
#include "factory_update.h"
#include "entity_utils.h"
#include "player.h"

static void ammo_update(
    engine_t *engine,
    entity_t *entity
)
{
    minimap_t *mp = get_mapped_entity(engine, "minimap")->data;

    if (mp->state) {
        set_position(entity, VECF(1597, 150));
    } else {
        set_position(entity, VECF(1867, 150));
    }
}

entity_t *create_player_ammo_entity(
    scene_t *scene,
    engine_t *engine
)
{
    entity_t *entity = FACTORY(engine, scene,
        factory_sprite("bullet"),
        factory_position(1597, 150, true),
        factory_scale(1.3, 1.3),
        factory_update(ammo_update)
    );

    return entity;
}
