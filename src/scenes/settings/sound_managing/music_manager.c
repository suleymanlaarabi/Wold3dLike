/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** music_manager
*/

#include "engine.h"
#include "settings.h"
#include <stdbool.h>

void music_manager(engine_t *engine, scene_t *new)
{
    slider_t *music_slider = build_slider(engine, new,
        VECF(605, 500))->data;
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    set->music_volume = music_slider->level;
}
