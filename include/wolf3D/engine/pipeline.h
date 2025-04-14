/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** wolf3d program entry
*/

#ifndef __GAME_ENGINE_PIPELINE_H__
    #define __GAME_ENGINE_PIPELINE_H__
    #include "engine.h"


/// PHASES
//  - Entity
void process_entity(
    engine_t *engine,
    sfRenderWindow *window,
    entity_t *entity
);
// - Event
void analyze_event(engine_t *engine);
// - Scene
void process_scene(engine_t *engine, scene_t *scene);
// - Concurency
void process_commands(
    engine_t *engine
);

#endif
