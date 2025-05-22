/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "factory_bouncing.h"
#include "factory_click.h"
#include "prefab.h"
#include "scene_utils.h"


void inventory(engine_t *engine, scene_t *new)
{
    SPAWN(engine, new,
        (
            button_prefab(VECF(780, 875), "MapButton", "MapButtonHover"),
            factory_click(change_scene_on_click, "editmap"),
            factory_bouncing(100.0)
        ),
        (
            button_prefab(VECF(780, 875), "MapButton", "MapButtonHover"),
            factory_click(change_scene_on_click, "editmap"),
            factory_bouncing(100.0)
        )
    );
}
