/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_SPRITE_FEATURE_H__
    #define __WOLF_SPRITE_FEATURE_H__
    #include "engine.h"
    #include <sys/types.h>
    #include <SFML/System.h>

typedef struct {
    uint cols;
    uint rows;
    sfVector2f size;
    sfVector2f padding;
} sprite_sheet_t;

typedef struct {
    uint start;
    uint end;
    float duration;
} transition_t;

typedef struct {
    sprite_sheet_t layout;
    uint index;
    transition_t transition;
} sprite_sheet_animation_t;

void update_sprite_sheet_animation();
void add_sprite_sheet_animation(
    entity_t *entity
);
void set_sprite_sheet_animation(
    entity_t *entity,
    transition_t *transition
);
void set_sprite_sheet_animation_layout(
    entity_t *entity,
    sprite_sheet_t *sheet
);

#endif
