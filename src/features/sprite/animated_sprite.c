/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "features/sprite_features.h"
#include "service/sprite_sheet.h"
#include "vec.h"
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <stdlib.h>
#include <string.h>

static void update_animation(void)
{
}

void add_tiled_animation_feature(
    entity_t *entity,
    sprite_sheet_t *sheet
)
{
    feature_t *feature = my_vec_emplace(&entity->features);
    sprite_sheet_animation_t *animation = malloc(
        sizeof(sprite_sheet_animation_t)
    );

    memcpy(&animation->layout, sheet, sizeof(sprite_sheet_t));
    animation->index = 0;
    animation->transition.duration = -1;
    feature->data = animation;
    feature->update = (void *) update_animation;
    feature->free_func = free;
    map_feature(entity, TILED_SPRITE, feature);
    set_sprite_layout(entity->element.sprite, sheet, 0);
}
