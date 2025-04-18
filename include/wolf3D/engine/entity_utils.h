/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#ifndef __MY_ENGINE_ENTITY_UTILS_H__
    #define __MY_ENGINE_ENTITY_UTILS_H__
    #include "engine.h"

entity_t *entity_with_sprite_scale(
    engine_t *engine,
    scene_t *scene,
    char *texture_key,
    sfVector2f scale
);

entity_t *entity_with_sprite_position(
    engine_t *engine,
    scene_t *scene,
    char *texture_key,
    sfVector2f pos
);

entity_t *set_position(entity_t *entity, sfVector2f pos);
entity_t *set_scale(entity_t *entity, sfVector2f scale);
entity_t *set_origin(entity_t *entity);

#endif
