/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** button_image
*/

#include <SFML/Graphics.h>
#include "engine.h"
#include "vec.h"

entity_t *create_button_entity(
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
