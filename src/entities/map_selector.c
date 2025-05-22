/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "factory_update.h"
#include "factory_map.h"
#include "map.h"
#include "my.h"
#include "player.h"
#include "vec.h"
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <stdio.h>

static void draw_map_selector(
    engine_t *engine,
    entity_t *entity
)
{
    ulong id = (ulong) entity->data;
    my_vec_t *vec = get_asset(engine, "map_textures");
    sfSprite **array = vec->data;
    sfSprite *spr = NULL;

    if (id >= vec->length) {
        entity->data = 0;
        id = 0;
    }
    spr = array[id];
    sfSprite_setTexture(spr, sfSprite_getTexture(spr), sfTrue);
    sfSprite_setPosition(spr, VECF(1650, 300));
    sfSprite_setScale(spr, VECF(1.5, 1.5));
    sfRenderWindow_drawSprite(engine->window, spr, NULL);
}

static void change_texture(
    NOUSED engine_t *engine,
    entity_t *en
)
{
    en->data += 1;
    if (en->data > (void *) MAP_EL_LEN) {
        en->data = (void *) NONE;
    }
}

entity_t *add_map_selector(
    scene_t *scene,
    engine_t *engine
)
{
    entity_t *entity = FACTORY(engine, scene,
        factory_update(draw_map_selector),
        factory_map("selector")
    );

    entity->data = 0;
    add_event(scene, sfKeyT, change_texture, entity);
    return entity;
}
