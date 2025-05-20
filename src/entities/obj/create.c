/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "hashtable.h"
#include "obj.h"
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>

wolf_obj_t *create_obj(
    engine_t *engine,
    wolf_obj_t *obj,
    char *texture_key
)
{
    sfTexture *texture = GET(engine->asset_server.textures, texture_key);
    sfSprite *spr = sfSprite_create();

    *obj = (wolf_obj_t) {0};
    sfSprite_setTexture(spr, texture, sfTrue);
    obj->spr = spr;
    return obj;
}
