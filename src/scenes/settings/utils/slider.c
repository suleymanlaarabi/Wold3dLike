/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** slider
*/

#include "engine.h"
#include "factory.h"
#include "factory_entity_data.h"
#include "factory_update.h"
#include "settings.h"
#include "vec.h"
#include <SFML/Graphics/CircleShape.h>
#include <SFML/Graphics/Color.h>
#include <SFML/Graphics/RectangleShape.h>
#include <SFML/Graphics/RenderTexture.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <SFML/Window/Event.h>

static slider_t *set_slider(settings_t *set)
{
    slider_t *data = malloc(sizeof(slider_t));
    sfVector2f rect_size = {
        set->window_width - (0.45 * set->window_width),
        RECT_THICKNESS 
    };
    sfColor outline_color = {210.0, 66.0, 35.0, 255.0};

    data->level = 50;
    data->pos.x = 0.0;
    data->pos.y = 0.0;
    data->rect_shape = sfRectangleShape_create();
    data->circle_shape = sfCircleShape_create();
    sfCircleShape_setRadius(data->circle_shape, SLIDER_CIRCLE_RADIUS);
    sfCircleShape_setFillColor(data->circle_shape, outline_color);
    sfRectangleShape_setFillColor(data->rect_shape, outline_color);
    sfRectangleShape_setSize(data->rect_shape, rect_size);
    sfRectangleShape_setOrigin(data->rect_shape, (sfVector2f){0.0, 0.0});
    return data;
}

void update_slider(engine_t *engine, entity_t *entity)
{
    slider_t *slider = entity->data;

    sfRenderWindow_drawRectangleShape(engine->window, slider->rect_shape, NULL);
    sfRenderWindow_drawCircleShape(engine->window, slider->circle_shape, NULL);
}



entity_t *build_slider(engine_t *engine, scene_t *scene, sfVector2f pos)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;
    slider_t *data = set_slider(set);
    entity_t *entity = NULL;
    sfVector2f circle_pos = {
        set->window_width_div_2 - SLIDER_CIRCLE_RADIUS,
        pos.y - 12.5
    };

    sfRectangleShape_setPosition(data->rect_shape, pos);
    sfCircleShape_setPosition(data->circle_shape, circle_pos);
    entity = FACTORY(engine, scene,
        factory_update(update_slider),
        factory_entity_data(data)
    );
    return entity;
}
