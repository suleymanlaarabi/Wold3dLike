/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** settings
*/

#include "settings.h"
#include "engine.h"
#include "factory_bouncing.h"
#include "factory_entity_data.h"
#include "factory_sprite.h"
#include "factory_position.h"
#include <SFML/Graphics.h>

#define ALLOC_STRUCT(st) alloc_struct( &SIZED_PTR(st))

void settings(engine_t *engine, scene_t *new)
{
    settings_t *set = ALLOC_STRUCT((settings_t) {});
    entity_t *entity = FACTORY(engine, new,
        factory_entity_data(set)
    );

    map_entity(engine, entity, "settings");
    FACTORY(engine, new, factory_sprite("SettingsBackground"),
        factory_position(960, 540, 1)
    );
    window_size_buttons(engine, new);
}
