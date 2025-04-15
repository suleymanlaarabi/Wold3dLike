/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __MY_ENGINE_TIMER_H__
    #define __MY_ENGINE_TIMER_H__
    #include "engine.h"

typedef enum {
    REPEATING,
    ONCE
} engine_timer_mode_t;

typedef struct {
    float duration;
    engine_timer_mode_t mode;
    float current_time;
} engine_timer_t;

engine_timer_t *register_timer(engine_t *engine);
bool just_finished(engine_timer_t *timer);
void set_timer_entity_lifetime(
    engine_timer_t *timer,
    entity_t *entity
);


#endif
