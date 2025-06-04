/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_INTERACTION_H_
    #define __WOLF_INTERACTION_H_
    #include "engine.h"
    #include "obj.h"

void door_interaction(engine_t *engine, sfVector2i pos);
void health_interaction(engine_t *engine, wolf_obj_t *obj);
void key_interaction(engine_t *engine, wolf_obj_t *obj);

#endif
