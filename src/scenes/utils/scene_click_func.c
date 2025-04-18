/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include "engine.h"
#include "my.h"

void close_window_on_click(engine_t *engine)
{
    sfRenderWindow_close(engine->window);
}

void change_scene_on_click(engine_t *engine,
    NOUSED entity_t *entity,
    char *data
)
{
    engine->current_scene = GET(engine->scenes, data);
}
