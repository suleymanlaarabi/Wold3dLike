/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "pipeline.h"
#include <SFML/System/Clock.h>
#include <SFML/System/Types.h>

static void update_mouse_pos(engine_t *engine)
{
    sfVector2u window_size = sfRenderWindow_getSize(engine->window);
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(engine->window);
    float scale_x = 1920.0f / window_size.x;
    float scale_y = 1080.0f / window_size.y;

    engine->mouse_pos.x = mouse_pos.x * scale_x;
    engine->mouse_pos.y = mouse_pos.y * scale_y;
}

void update_engine(engine_runnable_t *ctx)
{
    engine_t *engine = ctx->engine;

    update_mouse_pos(engine);
    engine->delta_time = sfTime_asSeconds(sfClock_restart(ctx->clock));
    analyze_event(engine);
    sfRenderWindow_clear(engine->window, sfBlack);
    process_scene(engine, engine->current_scene);
    process_commands(engine);
    sfRenderWindow_display(engine->window);
}

void run_engine(engine_t *engine)
{
    sfRenderWindow *window = engine->window;
    sfClock *clock = sfClock_create();

    while (sfRenderWindow_isOpen(window)) {
        update_mouse_pos(engine);
        engine->delta_time = sfTime_asSeconds(sfClock_restart(clock));
        analyze_event(engine);
        sfRenderWindow_clear(window, sfBlack);
        process_scene(engine, engine->current_scene);
        if (engine->sub_scene)
            process_scene(engine, engine->sub_scene);
        process_commands(engine);
        sfRenderWindow_display(window);
    }
    sfClock_destroy(clock);
    free_engine(engine);
}
