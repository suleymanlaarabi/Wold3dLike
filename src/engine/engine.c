/*
** EPITECH PROJECT, 2024
** myworld
** File description:
** source file
*/

#include "hashtable.h"
#include "vec.h"
#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include <engine/engine.h>
#include <stdlib.h>
#include <string.h>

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
        "game",
        sfClose,
        NULL
    );
    sfRenderWindow_setFramerateLimit(engine->window, 120);
    return engine;
}

void free_engine(engine_t *engine)
{
    sfRenderWindow_destroy(engine->window);
    sfCursor_destroy(engine->available_cursor.hovered);
    sfCursor_destroy(engine->available_cursor.normal);
    sfCursor_destroy(engine->available_cursor.text);
    free_asset_server(&engine->asset_server);
    clear_hashtable_custom(engine->scenes, (void (*)(void *)) free_scene);
    my_vec_free(&engine->commands_pool);
    free(engine);
}
