/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#include <SFML/System/Clock.h>
#include <stdlib.h>
#include <string.h>
#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include "hashtable.h"
#include "engine.h"
#include "vec.h"

engine_t *create_engine(void)
{
    engine_t *engine = malloc(sizeof(engine_t));

    engine->available_cursor.hovered = sfCursor_createFromSystem(sfCursorHand);
    engine->available_cursor.normal = sfCursor_createFromSystem(sfCursorArrow);
    engine->available_cursor.text = sfCursor_createFromSystem(sfCursorText);
    engine->current_scene = NULL;
    engine->scenes = init_table(400, NULL);
    my_vec_init(&engine->commands_pool, sizeof(command_t), 30);
    engine->mouse_left = false;
    create_asset_server(&engine->asset_server);
    engine->window = sfRenderWindow_create(
        (sfVideoMode) {1920, 1080, 32},
        "game", sfClose, NULL
    );
    engine->entity_map = init_table(400, NULL);
    sfRenderWindow_setFramerateLimit(engine->window, 120);
    return engine;
}

engine_runnable_t *create_ctx_engine(void)
{
    engine_runnable_t *ctx = malloc(sizeof(engine_runnable_t));

    ctx->engine = create_engine();
    ctx->clock = sfClock_create();
    return ctx;
}

void free_engine(engine_t *engine)
{
    sfRenderWindow_destroy(engine->window);
    sfCursor_destroy(engine->available_cursor.hovered);
    sfCursor_destroy(engine->available_cursor.normal);
    sfCursor_destroy(engine->available_cursor.text);
    free_asset_server(&engine->asset_server);
    clear_hashtable_custom(engine->scenes, (void (*)(void *)) free_scene);
    clear_hashtable_custom(engine->entity_map, NULL);
    my_vec_free(&engine->commands_pool);
    free(engine);
}
