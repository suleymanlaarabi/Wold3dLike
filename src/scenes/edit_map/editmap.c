/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "entity_kit.h"
#include "factory.h"
#include "factory_click.h"
#include "factory_map.h"
#include "factory_entity_data.h"
#include "map.h"
#include "prefab.h"
#include "factory_update.h"
#include "scene.h"
#include "scene_utils.h"
#include <SFML/Graphics.h>
#include <linux/limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include "edit_map.h"

static void free_editmap(editmap_state_t *map)
{
    sfRectangleShape_destroy(map->shape);
    free(map);
}

static editmap_state_t *init_map_state(void)
{
    editmap_state_t state = {
        .pos = VECF(200, 200),
        .cell_size = 25,
        .shape = sfRectangleShape_create(),
        .erase = false
    };

    reset_tile_rect_shape(&state);
    return ALLOC_STRUCT(state);
}

static void spawn_first_button(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new,
        button_prefab(VECF(300, 950), "SaveMapButton", "SaveMapButtonHover"),
        CLICK(save_editmap)
    );
    FACTORY(engine, new,
        button_prefab(VECF(650, 950), "ResetMapButton", "ResetMapButtonHover"),
        CLICK(clear_editmap)
    );
}

static void on_map_exit(engine_t *engine)
{
    wolf_map_t *cur_map = get_mapped_entity(engine, "map")->data;

    fill_map_border(cur_map);
}

static void inser_scene_event(scene_t *new)
{
    add_event(new, sfKeyEscape, change_scene_event, "menu");
    add_event(new, sfKeyEscape, on_map_exit, NULL);
    add_event(new, sfKeyLeft, left_map, NULL);
    add_event(new, sfKeyRight, right_map, NULL);
    add_event(new, sfKeyUp, top_map, NULL);
    add_event(new, sfKeyDown, bottom_map, NULL);
}

void editmap(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new,
        factory_update(draw_map_edit),
        factory_entity_data(init_map_state()),
        factory_map("editmap"),
        factory_entity_free(free_editmap)
    );
    inser_scene_event(new);
    add_event_handler(new, sfEvtMouseWheelMoved, (void *) update_size, NULL);
    spawn_first_button(engine, new);
    spawn_ui(engine, new);
    map_entity(engine,
        textbox_entity(engine, new, VECF(245, 110),
        VECF(600, 40)),
        "map_name"
    );
    add_map_selector(new, engine);
}
