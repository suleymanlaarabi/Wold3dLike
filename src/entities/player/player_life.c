/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "entity_kit.h"
#include "factory.h"
#include "factory_entity_data.h"
#include "factory_scale.h"
#include "factory_sprite.h"
#include "factory_update.h"
#include "player.h"
#include <SFML/Graphics.h>

static void life_update(
    engine_t *engine,
    entity_t *entity
)
{
    minimap_t *mp = get_mapped_entity(engine, "minimap")->data;
    sfVector2f pos = VECF(1560, 10);
    sfSprite *spr = entity->element.sprite;
    player_inventory_t *inventory = entity->data;

    if (!mp->state) {
        pos.x = 1830;
    }
    for (uint i = 0; i < inventory->life; i++) {
        sfSprite_setPosition(spr, pos);
        sfRenderWindow_drawSprite(engine->window, spr, NULL);
        pos.x -= 90;
    }
}

entity_t *player_life_entity(
    scene_t *scene,
    engine_t *engine,
    player_inventory_t *inventory
)
{
    entity_t *entity = FACTORY(engine, scene,
        factory_sprite("heart"),
        factory_scale(0.3, 0.3),
        factory_update(life_update),
        factory_entity_data(inventory)
    );

    entity->type = ENTITY_NONE;
    return entity;
}
