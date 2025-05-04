/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** hover_factory
*/

#include "engine.h"
#include "factory_hover.h"
#include "my.h"
#include "features/ui_features.h"

void on_hover_start(
    engine_t *engine,
    entity_t *entity,
    void *data)
{
    hover_action_t *action = (hover_action_t *)data;

    sfSprite_setTexture(entity->element.sprite,
        GET(engine->asset_server.textures, action->mouse_on), sfTrue);
    sfRenderWindow_setMouseCursor(
        engine->window,
        engine->available_cursor.hovered
    );
}

void on_hover_end(
    engine_t *engine,
    entity_t *entity,
    void *data)
{
    hover_action_t *action = (hover_action_t *)data;

    sfSprite_setTexture(entity->element.sprite,
        GET(engine->asset_server.textures, action->mouse_off), sfTrue);
    sfRenderWindow_setMouseCursor(
        engine->window, engine->available_cursor.normal);
}

static void add_hover_data(
    NOUSED engine_t *engine,
    entity_t *entity,
    hover_action_t *data
)
{
    add_hovered_func(entity, on_hover_start, on_hover_end, data);
}

entity_factory_t factory_hover(char *mouse_on, char *mouse_off)
{
    return new_factory(SIZED_PTR(((hover_action_t){
        mouse_on,
        mouse_off
    })), add_hover_data);
}
