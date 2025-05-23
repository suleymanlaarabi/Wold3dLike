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
#include "scene.h"
#include "factory_entity_data.h"
#include "factory_update.h"
#include <SFML/Graphics/RectangleShape.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Types.h>

void draw_inventory(engine_t *engine, entity_t *entity)
{
    sfRenderWindow_drawRectangleShape(engine->window, entity->data, NULL);
}

void inventory(engine_t *engine, scene_t *new)
{
    sfRectangleShape *background = sfRectangleShape_create();

    sfRectangleShape_setFillColor(background, (sfColor) {10, 10, 10, 120});
    sfRectangleShape_setSize(background, VECF_SPLAT(2000));
    SPAWN(engine, new,
        (factory_update(draw_inventory),
            factory_entity_data(background),
            factory_entity_free(sfRectangleShape_destroy)
        ),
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
