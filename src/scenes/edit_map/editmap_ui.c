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
}

void spawn_ui(engine_t *engine, scene_t *new)
{
    spawn_zoom_ui(engine, new);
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
