/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "factory_update.h"
#include "factory_entity_data.h"
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Text.h>
#include <SFML/Graphics/Types.h>
#include <stdio.h>
#include "player.h"

static void render_player_state(
    engine_t *engine,
    entity_t *entity
)
{
    player_state_t *state = get_asset(engine, "state");
    char str[256] = {0};
    sfText *txt = entity->data;

    sprintf(str, "Score: %u", state->score);
    sfText_setString(txt, str);
    sfRenderWindow_drawText(engine->window, txt, NULL);
}

entity_t *add_state_display(
    engine_t *engine,
    scene_t *scene
)
{
    entity_t *entity = FACTORY(engine, scene,
        factory_update(render_player_state),
        factory_entity_data(sfText_create())
    );
    sfText *txt = entity->data;

    sfText_setFont(txt, GET_FONT(engine, arial));
    sfText_setPosition(txt, VECF(50, 250));
    sfText_setColor(txt, sfWhite);
    entity->free_func = (void *) sfText_destroy;
    return entity;
}
