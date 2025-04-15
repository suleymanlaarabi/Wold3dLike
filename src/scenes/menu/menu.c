/*
** EPITECH PROJECT, 2025
** wolf
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "hashtable.h"
#include "vec.h"
#include "entity_utils.h"
#include <SFML/System/Vector2.h>
#include <stdio.h>
#include <string.h>


entity_t *entity_sprite_with_position(
    engine_t *engine,
    scene_t *scene,
    const char *texture_key,
    sfVector2f pos
)
{
    entity_t *entity = create_sprite_entity(
        my_vec_emplace(&scene->entities),
        ht_get(engine->asset_server.textures, (char *) texture_key),
        NULL
    );

    set_position(entity, pos);
    return entity;
}

void menu(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new,
        factory_sprite("background"),
        factory_position(100, 100)
    );
}
