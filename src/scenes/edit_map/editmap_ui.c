/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "edit_map.h"
#include "factory_click.h"
#include "prefab.h"
#include "procedurale.h"

static void spawn_zoom_ui(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new,
        button_prefab(VECF(1700, 550), "UpscaleMapButton",
        "UpscaleMapButtonHover"),
        CLICK(increase_cell_size)
    );
    FACTORY(engine, new,
        button_prefab(VECF(1700, 750), "DownscaleMapButton",
        "DownscaleMapButtonHover"),
        CLICK(reduce_cell_size)
    );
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
}

static void generate_map_action(engine_t *engine)
{
    get_mapped_entity(engine, "map")->data = generate_map(30);
}

static void generate_map_action_rand(engine_t *engine)
{
    get_mapped_entity(engine, "map")->data = generate_map_random(30);
}

void spawn_ui(engine_t *engine, scene_t *new)
{
    spawn_zoom_ui(engine, new);
    FACTORY(engine, new,
        button_prefab(VECF(1700, 950), "ChangePenButton",
        "ChangePenButtonHover"),
        CLICK(toggle_erase_mode)
    );
    FACTORY(engine, new,
        button_prefab(VECF(1350, 750), "ChangePenButton",
        "ChangePenButtonHover"),
        CLICK(generate_map_action)
    );
    FACTORY(engine, new,
        button_prefab(VECF(1000, 750), "ChangePenButton",
        "ChangePenButtonHover"),
        CLICK(generate_map_action_rand)
    );
}
