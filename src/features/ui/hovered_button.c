/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderWindow.h>
#include "my.h"
#include "engine.h"
#include "features/ui_features.h"

static void update_hovered(
    NOUSED engine_t *engine,
    entity_t *entity
)
{
    sfRenderWindow_setMouseCursor(
        engine->window,
        engine->available_cursor.hovered
    );
    sfSprite_setScale(entity->element.sprite, VECF(1.2, 1.2));
}

static void remove_hovered(
    NOUSED engine_t *engine,
    entity_t *entity
)
{
    sfRenderWindow_setMouseCursor(
        engine->window,
        engine->available_cursor.normal
    );
    sfSprite_setScale(entity->element.sprite, VECF(1., 1.));
}

entity_t *add_hovered_button(
    entity_t *entity
)
{
    sfFloatRect bounds = sfSprite_getGlobalBounds(entity->element.sprite);

    sfSprite_move(
        entity->element.sprite,
        VECF(bounds.width / 2,
            bounds.height / 2
        )
    );
    sfSprite_setOrigin(
        entity->element.sprite,
        VECF(bounds.width / 2,
            bounds.height / 2
        ));
    add_hovered_func(
        entity,
        (void *) update_hovered,
        (void *) remove_hovered,
        NULL
    );
    return entity;
}
