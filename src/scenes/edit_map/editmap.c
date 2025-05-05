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
        .cell_size = 50,
        .shape = sfRectangleShape_create(),
        .erase = false
    };

    sfRectangleShape_setSize(state.shape, VECF_SPLAT(state.cell_size));
    sfRectangleShape_setFillColor(state.shape, sfBlack);
    sfRectangleShape_setOutlineThickness(state.shape, 3);
    sfRectangleShape_setOutlineColor(state.shape, sfWhite);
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

static void spawn_ui(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new,
        button_prefab(VECF(1000, 950), "UpscaleMapButton",
        "UpscaleMapButtonHover"),
        CLICK(increase_size)
    );
    FACTORY(engine, new,
        button_prefab(VECF(1350, 950), "DownscaleMapButton",
        "DownscaleMapButtonHover"),
        CLICK(reduce_size)
    );
    FACTORY(engine, new,
        button_prefab(VECF(1700, 950), "ChangePenButton",
        "ChangePenButtonHover"),
        CLICK(toggle_erase_mode)
    );
}

void editmap(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new,
        factory_update(draw_map_edit),
        factory_entity_data(init_map_state()),
        factory_map("editmap"),
        factory_entity_free(free_editmap)
    );
    add_event(new, sfKeyEscape, (void *) change_scene_event, "menu");
    spawn_first_button(engine, new);
    spawn_ui(engine, new);
    map_entity(engine,
        textbox_entity(engine, new, VECF(245, 110),
        VECF(600, 40)),
        "map_name"
    );
}
