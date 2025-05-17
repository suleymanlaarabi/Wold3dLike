/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** window_size
*/

#include "my.h"
#include "settings.h"
#include "engine.h"
#include "factory_sprite.h"
#include "factory_click.h"
#include "factory_hover.h"
#include "factory_position.h"
#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/System/Vector2.h>
#include <SFML/Window/VideoMode.h>

static const window_size_t window_size[] = {
    {HD_WIDTH, HD_HEIGHT},
    {FULL_HD_WIDTH, FULL_HD_HEIGHT},
    {MAX_SIZE_WIDTH, MAX_SIZE_HEIGHT}
};

void change_window_size
(
    engine_t *engine,
    NOUSED entity_t *entity,
    window_size_t *window_size
)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    set->window_height = window_size->height;
    set->window_width = window_size->width;
    set->window_height_div_2 = window_size->height / 2.0;
    set->window_width_div_2 = window_size->width / 2.0;
    set->num_ray = set->window_width;
    sfRenderWindow_setSize(engine->window,
        (sfVector2u){set->window_width, set->window_height});
}

void fill_set(settings_t *set, sfVideoMode *video_mod)
{
    set->window_height = video_mod->height;
    set->window_width = video_mod->width;
    set->window_height_div_2 = video_mod->height / 2.0;
    set->window_width_div_2 = video_mod->width / 2.0;
    set->num_ray = video_mod->width;
}

void click_full_screen_button
(
    engine_t *engine,
    NOUSED entity_t *entity,
    NOUSED void *no_uses
)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;
    sfVideoMode mode;
    sfUint32 style;
    sfRenderWindow *new_window;

    set->full_screen = !set->full_screen;
    if (set->full_screen) {
        mode = sfVideoMode_getDesktopMode();
        style = sfFullscreen;
        fill_set(set, &mode);
    } else {
        mode = (sfVideoMode){1920, 1080, 32};
        style = sfClose;
    }
    sfRenderWindow_destroy(engine->window);
    new_window = sfRenderWindow_create(mode, "The Wolf3D", style, NULL);
    if (!new_window)
        exit(84);
    engine->window = new_window;
}

static void full_screen_factory(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new, factory_sprite("ChangeScreen"),
        factory_position(250, 265, 1),
        factory_hover("ChangeScreenHover", "ChangeScreen"),
        factory_click((click_func_t)click_full_screen_button, NULL)
    );
}

void window_size_buttons(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new, factory_sprite("900Button"),
        factory_position(550, 265, 1),
        factory_hover("900ButtonHover", "900Button"),
        factory_click((click_func_t)change_window_size,
        (void *)&window_size[0])
    );
    FACTORY(engine, new, factory_sprite("FullHdButton"),
        factory_position(960, 265, 1),
        factory_hover("FullHdButtonHover", "FullHdButton"),
        factory_click((click_func_t)change_window_size,
        (void *)&window_size[1])
    );
    FACTORY(engine, new, factory_sprite("4kButton"),
        factory_position(1370, 265, 1),
        factory_hover("4kButtonHover", "4kButton"),
        factory_click((click_func_t)change_window_size,
        (void *)&window_size[2])
    );
    full_screen_factory(engine, new);
}
