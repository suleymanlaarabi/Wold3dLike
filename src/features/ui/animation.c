/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** so
*/

#include "engine.h"
#include "features/ui_features.h"
#include "my.h"
#include <SFML/Graphics/Sprite.h>

static void update_animation(
    NOUSED engine_t *engine,
    entity_t *entity
)
{
    sfSprite_rotate(entity->element.sprite, 1);
}

static void stop_animation(
    NOUSED engine_t *engine,
    entity_t *entity
)
{
    sfSprite_setRotation(entity->element.sprite, 0);
}

void add_animation_feature(
    entity_t *entity
)
{
    add_hovered_func(
        entity,
        (void *) update_animation,
        (void *) stop_animation,
        NULL
    );
}
