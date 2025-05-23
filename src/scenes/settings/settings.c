/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** settings
*/

#include "settings.h"
#include "engine.h"
#include "factory.h"
#include "factory_bouncing.h"
#include "factory_sprite.h"
#include "prefab.h"
#include "factory_click.h"
#include "factory_hover.h"
#include "factory_position.h"
#include "scene_utils.h"
#include <SFML/Graphics.h>

static void settings_exit(
    NOUSED engine_t *engine
)
{
}

static void settings_start(
    NOUSED engine_t *engine
)
{
}

void settings(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new,
        sprite_prefab(960, 540, "SettingsBackground")
    );
    FACTORY(engine, new, factory_sprite("QuitButton"),
        factory_position(1813, 105, 1),
        factory_hover("QuitButtonHover", "QuitButton"),
        factory_click((click_func_t)change_scene_on_click, "menu"),
        factory_bouncing(1.04)
    );
    window_size_buttons(engine, new);
    music_manager(engine, new);
    sound_effect_manager(engine, new);
    mouse_sensibilty(engine, new);
    add_event(new, sfKeyEscape, (void *) change_scene_event, "menu");
    new->exit = (void *) settings_exit;
    new->start = (void *) settings_start;
}
