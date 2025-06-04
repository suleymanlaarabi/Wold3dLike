/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** sound_effect_manager
*/

#include "engine.h"
#include "my.h"
#include "settings.h"

void sound_effect_manager(engine_t *engine, scene_t *new)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;
    NOUSED slider_t *sound_slider = build_slider(engine, new,
        (sfVector2f){605, 650.0}, &set->sound_effect_volume)->data;
}
