/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** slider
*/

#include "engine.h"
#include "factory.h"
#include "factory_entity_data.h"
#include "factory_position.h"
#include "factory_update.h"
#include "settings.h"
#include <SFML/Config.h>
#include <SFML/Graphics/CircleShape.h>
#include <SFML/Graphics/Color.h>
#include <SFML/Graphics/Rect.h>
#include <SFML/Graphics/RectangleShape.h>
#include <SFML/Graphics/RenderTexture.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <SFML/Window/Event.h>
#include <SFML/Window/Mouse.h>
#include <math.h>
#include <stdbool.h>

static slider_t *set_slider(settings_t *set)
{
    slider_t *data = malloc(sizeof(slider_t));
    sfVector2f rect_size = {
        set->window_width - (0.45 * set->window_width),
        RECT_THICKNESS 
    };
    sfColor outline_color = {210.0, 66.0, 35.0, 255.0};

    data->level = 50;
    data->rect_shape = sfRectangleShape_create();
    data->circle_shape = sfCircleShape_create();
    sfCircleShape_setRadius(data->circle_shape, SLIDER_CIRCLE_RADIUS);
    sfCircleShape_setFillColor(data->circle_shape, outline_color);
    sfRectangleShape_setFillColor(data->rect_shape, outline_color);
    sfRectangleShape_setSize(data->rect_shape, rect_size);
    return data;
}

uint compute_level(sfFloatRect *float_rect, float x_circle_pos)
{
    uint level = ((x_circle_pos - float_rect->left) / float_rect->width) * 100;

    return level;
}

void update_slider(engine_t *engine, entity_t *entity)
{
    slider_t *slider = entity->data;
    sfFloatRect rect_shape = 
        sfRectangleShape_getGlobalBounds(slider->rect_shape);
    sfVector2f mouse_pos = {engine->mouse_pos.x, engine->mouse_pos.y};
    sfVector2f new_circle_pos = {mouse_pos.x,
        sfCircleShape_getPosition(slider->circle_shape).y};

    rect_shape.height += 30.0;
    rect_shape.top -= 10.0;
    sfRenderWindow_drawRectangleShape(engine->window, slider->rect_shape,
        NULL);
    sfRenderWindow_drawCircleShape(engine->window, slider->circle_shape,
        NULL);
    if (sfMouse_isButtonPressed(sfMouseLeft) == sfTrue &&
        sfFloatRect_contains(&rect_shape, mouse_pos.x, mouse_pos.y) == sfTrue) {
        sfCircleShape_setPosition(((slider_t *)entity->data)->circle_shape,
        new_circle_pos);
        ((slider_t *)entity->data)->level = compute_level(&rect_shape,
            mouse_pos.x);
    }
}

entity_t *build_slider(engine_t *engine, scene_t *scene, sfVector2f pos)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;
    slider_t *data = set_slider(set);
    entity_t *entity = NULL;
    sfVector2f circle_pos = {
        set->window_width_div_2 - SLIDER_CIRCLE_RADIUS,
        pos.y + 7.0
    };

    sfCircleShape_setOrigin(data->circle_shape,
        (sfVector2f){SLIDER_CIRCLE_RADIUS, SLIDER_CIRCLE_RADIUS});
    sfRectangleShape_setPosition(data->rect_shape, pos);
    sfCircleShape_setPosition(data->circle_shape, circle_pos);
    entity = FACTORY(engine, scene,
        factory_update(update_slider),
        factory_entity_data(data)
    );
    return entity;
}
