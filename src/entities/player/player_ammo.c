/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "factory_entity_data.h"
#include "engine.h"
#include "entity_kit.h"
#include "factory.h"
#include "factory_position.h"
#include "factory_scale.h"
#include "factory_sprite.h"
#include "factory_update.h"
#include "entity_utils.h"
#include "player.h"
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Text.h>
#include <SFML/Graphics/Types.h>
#include <stdio.h>

static void ammo_update(
    engine_t *engine,
    entity_t *entity
)
{
    player_t *player = fetch_player(engine);
    minimap_t *mp = get_mapped_entity(engine, "minimap")->data;
    const gun_t *gun = get_current_gun(player);
    char ammo_str[256] = {0};

    if (mp->state) {
        set_position(entity, VECF(1597, 150));
        sfText_setPosition(entity->data, VECF(1507, 120));
    } else {
        set_position(entity, VECF(1867, 150));
        sfText_setPosition(entity->data, VECF(1777, 120));
    }
    sprintf(ammo_str, "%d", gun->munitions);
    sfText_setString(entity->data, ammo_str);
    sfRenderWindow_drawText(engine->window, entity->data, NULL);
}

entity_t *create_player_ammo_entity(
    scene_t *scene,
    engine_t *engine
)
{
    sfText *txt = sfText_create();

    sfText_setFont(txt, GET_FONT(engine, arial));
    sfText_setCharacterSize(txt, 50);
    return FACTORY(engine, scene,
        PREFAB(factory_sprite("bullet"),
        factory_position(1597, 150, true),
        factory_scale(1.3, 1.3)),
        factory_entity_data(txt),
        factory_entity_free(sfText_destroy),
        factory_update(ammo_update)
    );
}
