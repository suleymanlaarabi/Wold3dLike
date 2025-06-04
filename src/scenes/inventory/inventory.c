/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "scene.h"
#include "factory_entity_data.h"
#include "factory_update.h"
#include "engine.h"
#include "player.h"
#include <SFML/Graphics.h>

void draw_inventory(engine_t *engine, entity_t *entity)
{
    sfRenderWindow_drawRectangleShape(engine->window, entity->data, NULL);
}

void draw_inventory_key(engine_t *engine, entity_t *entity)
{
    player_t *player = fetch_player(engine);

    if (player->inventory.has_key)
        sfRenderWindow_drawSprite(engine->window, entity->data, NULL);
}

static void setup_shape(
    engine_t *engine,
    sfSprite *key,
    sfRectangleShape *background
)
{
    sfSprite_setPosition(key, VECF_SPLAT(300));
    sfSprite_setScale(key, VECF_SPLAT(3));
    sfSprite_setTexture(key, GET_TEXTURE(engine, key), sfTrue);
    sfRectangleShape_setFillColor(background, (sfColor) {10, 10, 10, 120});
    sfRectangleShape_setSize(background, VECF_SPLAT(2000));
}

void inventory(engine_t *engine, scene_t *new)
{
    sfRectangleShape *background = sfRectangleShape_create();
    sfSprite *key = sfSprite_create();

    setup_shape(engine, key, background);
    SPAWN(engine, new,
        (factory_update(draw_inventory),
            factory_entity_data(background),
            factory_entity_free(sfRectangleShape_destroy)
        ),
        (factory_update(draw_inventory_key),
            factory_entity_data(key),
            factory_entity_free(sfSprite_destroy)
        )
    );
}
