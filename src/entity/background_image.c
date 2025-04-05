/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include "engine.h"
#include "vec.h"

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
