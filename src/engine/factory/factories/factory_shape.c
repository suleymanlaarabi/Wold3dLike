/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "my.h"
#include <SFML/Graphics.h>
#include <SFML/Graphics/CircleShape.h>

static void circle_shape_factory_func(
    NOUSED engine_t *engine,
    entity_t *entity,
    sfCircleShape *shape
)
{
    entity->element.circle = shape;
    entity->type = ENTITY_CIRCLE_SHAPE;
}

entity_factory_t factory_circle_shape(
    float size,
    sfColor color
)
{
    sfCircleShape *circle = sfCircleShape_create();

    sfCircleShape_setPointCount(circle, 5);
    sfCircleShape_setRadius(circle, size);
    sfCircleShape_setFillColor(circle, color);
    return (entity_factory_t) {
        .data = circle,
        .func = (void *) circle_shape_factory_func
    };
}
