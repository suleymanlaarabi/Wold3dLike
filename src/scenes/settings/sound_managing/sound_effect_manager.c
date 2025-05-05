/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** sound_effect_manager
*/

#include "engine.h"
#include "settings.h"

void sound_effect_manager(engine_t *engine, scene_t *new)
{
    slider_t *sound_slider = (slider_t *)build_slider(engine, new,
        (sfVector2f){425, 650.0});
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    set->sound_effect_volume = sound_slider->level;
}
