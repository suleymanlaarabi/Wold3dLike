/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#include <SFML/Graphics/Image.h>
#include <SFML/Window/WindowBase.h>
#include <stdlib.h>
#include <string.h>
#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include <time.h>
#include "assets.h"
#include "hashtable.h"
#include "engine.h"
#include "vec.h"

void create_textures(engine_t *engine)
{
    for (size_t i = 0; assets_table[i].key; i++)
        ht_insert(engine->asset_server.textures, assets_table[i].key,
    sfTexture_createFromFile(assets_table[i].path, NULL));
}

void set_icon(engine_t *engine, char *icon_path)
{
    const sfUint8 *icon = NULL;
    sfImage *icon_image = NULL;

    if (!icon_path)
        return;
    icon_image = sfImage_createFromFile(icon_path);
    if (icon_image) {
        icon = sfImage_getPixelsPtr(icon_image);
        sfImage_destroy(icon_image);
    }
    if (icon)
        sfRenderWindow_setIcon(engine->window, 32, 32, icon);
}

static void load_engine_cursors(engine_t *engine)
{
    engine->available_cursor.hovered = sfCursor_createFromSystem(sfCursorHand);
    engine->available_cursor.normal = sfCursor_createFromSystem(sfCursorArrow);
    engine->available_cursor.text = sfCursor_createFromSystem(sfCursorText);
}

engine_t *create_engine(char *title, char *icon_path)
{
    static sfContextSettings settings = {0};
    engine_t *engine = malloc(sizeof(engine_t));

    srand(time(NULL));
    engine->sub_scene = NULL;
    load_engine_cursors(engine);
    engine->current_scene = NULL;
    engine->scenes = init_table(400, NULL);
    my_vec_init(&engine->commands_pool, sizeof(command_t), 30);
    engine->mouse_left = false;
    create_asset_server(&engine->asset_server);
    engine->window = sfRenderWindow_create(VIDEO_MODE,
        title, sfClose, &settings);
    engine->entity_map = init_table(400, NULL);
    sfRenderWindow_setFramerateLimit(engine->window, 120);
    create_textures(engine);
    set_icon(engine, icon_path);
    return engine;
}

engine_runnable_t *create_ctx_engine(void)
{
    engine_runnable_t *ctx = malloc(sizeof(engine_runnable_t));

    ctx->engine = create_engine("Debug", "./");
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
