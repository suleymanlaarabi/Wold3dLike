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
#include <SFML/Graphics.h>
#include <stdlib.h>
#include <string.h>

static bool handle_end_animation(
    sprite_sheet_animation_t *sheet
)
{
    if (sheet->index > sheet->transition.end) {
        if (sheet->transition.loop == false)
            sheet->transition.duration = 0;
        sheet->index = sheet->transition.start;
        return true;
    }
    return false;
}

static void update_animation(
    engine_t *engine,
    entity_t *entity,
    sprite_sheet_animation_t *sheet
)
{
    if (sheet->transition.duration == 0)
        return;
    sheet->transition.elapsed_time -= engine->delta_time;
    if (sheet->transition.elapsed_time < 0) {
        sheet->index += 1;
        if (handle_end_animation(sheet)) {
            set_sprite_layout(
                entity->element.sprite, &sheet->layout, sheet->index);
            return;
        }
        set_sprite_layout(
            entity->element.sprite, &sheet->layout, sheet->index);
        sheet->transition.elapsed_time = sheet->transition.duration;
    }
}

void add_tiled_animation_feature(
    entity_t *entity,
    const sprite_sheet_animation_t *sheet
)
{
    feature_t *feature = my_vec_emplace(&entity->features);
    sprite_sheet_animation_t *animation = malloc(
        sizeof(sprite_sheet_animation_t)
    );

    memcpy(animation, sheet, sizeof(sprite_sheet_animation_t));
    feature->data = animation;
    feature->update = (void *) update_animation;
    feature->free_func = free;
    map_feature(entity, TILED_SPRITE, feature);
    set_sprite_layout(entity->element.sprite, &animation->layout, 0);
}
