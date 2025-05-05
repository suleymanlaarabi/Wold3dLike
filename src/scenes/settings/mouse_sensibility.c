/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** mouse_sensibility
*/

#include "engine.h"
#include "settings.h"

void mouse_sensibilty(engine_t *engine, scene_t *new)
{
    slider_t *mouse_sensibilty = (slider_t *)build_slider(engine, new,
        (sfVector2f){605.0, 800.0});
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    set->rotation_speed = mouse_sensibilty->level;
}
