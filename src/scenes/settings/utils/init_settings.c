/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** set_settings
*/

#include "engine.h"
#include "factory.h"
#include "factory_entity_data.h"
#include "settings.h"
#include <stdio.h>

static void fill_set(settings_t *set)
{
    set->window_height = FULL_HD_HEIGHT;
    set->window_width = FULL_HD_WIDTH;
    set->music_volume = 50;
    set->window_height_div_2 = FULL_HD_HEIGHT / 2.0;
    set->window_width_div_2 = FULL_HD_WIDTH / 2.0;
    set->rotation_speed = set->window_width;
    set->rotation_speed = 50;
    set->full_screen = false;
    set->sound_effect_volume = 50;
}

void init_set(engine_t *engine, scene_t *scene)
{
    settings_t *set = malloc(sizeof(settings_t));
    entity_t *entity = FACTORY(engine, scene,
        factory_entity_data(set)
    );
    FILE *f = fopen("./settings.conf", "rb");

    entity->free_func = free;
    map_entity(engine, entity, "settings");
    fill_set(set);
    if (!f)
        return;
    fread(set, sizeof(settings_t), 1, f);
    fclose(f);
}
