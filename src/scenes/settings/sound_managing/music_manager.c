/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** music_manager
*/

#include "engine.h"
#include "settings.h"

void music_manager(engine_t *engine, scene_t *new)
{
    slider_t *music_slider = (slider_t *)build_slider(engine, new,
        (sfVector2f){605.0, 500.0});
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    set->music_volume = music_slider->level;
}
