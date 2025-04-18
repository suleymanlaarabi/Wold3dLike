/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_UI_FEATURE_H__
    #define __WOLF_UI_FEATURE_H__
    #include "engine.h"

typedef void (*on_action_t) (engine_t *engine, entity_t *entity, void *data);

typedef struct {
    on_action_t on_action;
    on_action_t on_end;
    void *state;
    void *data;
} action_t;

// SPRITE
void add_animated_sprite_cheat(void);

// UI
entity_t *default_button(
    entity_t *entity,
    sfVector2f pos
);
entity_t *add_hovered_button(
    entity_t *entity
);
entity_t *create_scene_button(
    entity_t *entity,
    sfTexture *texture,
    const char *scene_name
);
entity_t *add_hovered_func(
    entity_t *entity,
    on_action_t on_hovered,
    on_action_t on_end,
    void *data
);
entity_t *clickable_scene(
    entity_t *entity,
    const char *scene_name
);
entity_t *add_clickable(
    entity_t *entity,
    on_action_t on_click,
    void *data
);
entity_t *add_bouncing_func(
    entity_t *entity,
    float *scale_factor
);

#endif
