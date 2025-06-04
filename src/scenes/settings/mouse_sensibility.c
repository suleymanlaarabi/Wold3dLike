/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** mouse_sensibility
*/

#include "engine.h"
#include "my.h"
#include "settings.h"

void mouse_sensibilty(engine_t *engine, scene_t *new)
{
    settings_t *set = get_mapped_entity(engine, "settings")->data;
    NOUSED slider_t *mouse_sensibilty = build_slider(engine, new,
        (sfVector2f){605.0, 800.0}, &set->rotation_speed)->data;
}
