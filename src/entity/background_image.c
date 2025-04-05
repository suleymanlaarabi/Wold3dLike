/*
** EPITECH PROJECT, 2024
** myworld
** File description:
** source file
*/

#include "engine/engine.h"
#include "vec.h"
#include <SFML/Graphics.h>

entity_t *create_background_entity(
    scene_t *scene,
    sfTexture *texture
)
{
    return create_sprite_entity(
        my_vec_emplace(&scene->entities),
        texture,
        NULL
    );
}
