/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_SPRITE_FEATURE_H__
    #define __WOLF_SPRITE_FEATURE_H__
    #include "engine.h"
    #include "sprite_sheet.h"
    #include <sys/types.h>
    #include <SFML/System.h>

typedef struct {
    uint start;
    uint end;
    float duration;
    float elapsed_time;
    bool loop;
} transition_t;

typedef struct {
    sprite_sheet_t layout;
    uint index;
    transition_t transition;
} sprite_sheet_animation_t;

void update_sprite_sheet_animation(void);
void add_tiled_animation_feature(
    entity_t *entity,
    const sprite_sheet_animation_t *sheet
);
void set_sprite_sheet_animation(
    entity_t *entity,
    transition_t *transition
);
void set_sprite_sheet_animation_layout(
    entity_t *entity,
    sprite_sheet_t *sheet
);
void set_entity_transition(
    entity_t *entity,
    const transition_t *transition
);
#endif
