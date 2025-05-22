/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** music_manager
*/

#include "engine.h"
#include "my.h"
#include "settings.h"
#include <stdbool.h>

void music_manager(engine_t *engine, scene_t *new)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;
    NOUSED slider_t *music_slider = build_slider(engine, new,
        VECF(605, 500), &set->music_volume)->data;
}
