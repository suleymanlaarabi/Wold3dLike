/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "entity_kit.h"
#include "factory.h"
#include "factory_entity_data.h"
#include "entity_kit.h"
#include "factory_hover.h"
#include "factory_update.h"
#include "my.h"
#include "vec.h"
#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Window/Mouse.h>
#include <stdbool.h>
#include <stdio.h>

static void init_textbox_shape(
    sfRectangleShape *cursor,
    sfRectangleShape *box,
    sfVector2f position,
    sfVector2f size
)
{
    sfRectangleShape_setPosition(box, position);
    sfRectangleShape_setSize(box, size);
    sfRectangleShape_setFillColor(box, sfColor_fromRGB(240, 240, 240));
    sfRectangleShape_setOutlineColor(box, sfBlack);
    sfRectangleShape_setOutlineThickness(box, 2);
    sfRectangleShape_setSize(cursor, (sfVector2f){2, 28});
    sfRectangleShape_setFillColor(cursor, sfBlack);
}

static void init_textbox_text(
    sfText *text,
    sfFont *font,
    sfVector2f position
)
{
    sfText_setFont(text, font);
    sfText_setCharacterSize(text, 24);
    sfText_setFillColor(text, sfBlack);
    sfText_setPosition(text, (sfVector2f){position.x + 5, position.y + 5});
}

textbox_t *init_textbox_data(
    sfVector2f position,
    sfVector2f size,
    sfFont* font
)
{
    textbox_t *tb = malloc(sizeof(textbox_t));

    tb->enable = false;
    tb->cursor = sfRectangleShape_create();
    tb->box = sfRectangleShape_create();
    init_textbox_shape(tb->cursor, tb->box, position, size);
    tb->font = font;
    tb->text = sfText_create();
    init_textbox_text(tb->text, font, position);
    tb->input[0] = '\0';
    tb->input_length = 0;
    return tb;
}

void textbox_draw(textbox_t *tb, sfRenderWindow* window)
{
    sfRenderWindow_drawRectangleShape(window, tb->box, NULL);
    sfRenderWindow_drawText(window, tb->text, NULL);
    sfRenderWindow_drawRectangleShape(window, tb->cursor, NULL);
}

void textbox_update(
    engine_t *engine,
    entity_t *entity
)
{
    textbox_t *tb = entity->data;
    sfFloatRect textBounds = sfText_getGlobalBounds(tb->text);

    sfRectangleShape_setPosition(
        tb->cursor,
        VECF(textBounds.left + textBounds.width + 2, textBounds.top)
    );
    textbox_draw(tb, engine->window);
}

void textbox_handle_event(
    NOUSED engine_t *engine,
    sfEvent *event,
    textbox_t *tb
)
{
    if (!tb->enable)
        return;
    if (event->text.unicode == 8) {
        if (tb->input_length > 0) {
            tb->input_length -= 1;
            tb->input[tb->input_length] = '\0';
        }
    }
    if (event->text.unicode >= 32 && event->text.unicode < 127) {
        if (tb->input_length < MAX_INPUT_LENGTH - 1) {
            tb->input[tb->input_length] = (char)event->text.unicode;
            tb->input_length += 1;
            tb->input[tb->input_length] = '\0';
        }
    }
    sfText_setString(tb->text, tb->input);
}

static void textbox_destroy(textbox_t *tb)
{
    sfRectangleShape_destroy(tb->box);
    sfText_destroy(tb->text);
    sfRectangleShape_destroy(tb->cursor);
    free(tb);
}

static void enable_textbox(
    NOUSED engine_t *engine,
    entity_t *entity
)
{
    ((textbox_t *) entity->data)->enable = true;
}

static void disable_textbox(
    NOUSED engine_t *engine,
    entity_t *entity
)
{
    ((textbox_t *) entity->data)->enable = false;
}

entity_t *textbox_entity(
    engine_t *engine,
    scene_t *scene,
    sfVector2f position,
    sfVector2f size
)
{
    sfFont *font = GET_FONT(engine, arial);
    textbox_t *data = init_textbox_data(position, size, font);
    entity_t *entity = FACTORY(engine, scene,
        factory_update(textbox_update),
        factory_hover_func((void *) enable_textbox, (void *) disable_textbox),
        factory_entity_data(data)
    );
    event_handler_t event = {(void *)textbox_handle_event, data};

    entity->element.sprite = sprite_sized_by_rect(data->box);
    entity->type = ENTITY_SPRITE;
    entity->free_func = (void *) textbox_destroy;
    my_vec_push(&scene->event_handlers[sfEvtTextEntered], &event);
    return entity;
}
