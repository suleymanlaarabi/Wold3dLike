/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** wolf3d source file
*/

#ifndef __WOLF_OBJ_H__
    #define __WOLF_OBJ_H__
    #include "engine.h"
    #include <SFML/Graphics.h>
    #include <SFML/System.h>
    #define OBJ(p, s) ((wolf_obj_t) { .pos = p, .spr = s })
    #define OBJR(p, s) &OBJ(p, s)
    #define GET_OBJS(p) get_player_objs(p)
    #define PUSH_OBJS(p, ...) my_vec_push_all(GET_OBJS(p), __VA_ARGS__, NULL)

struct wolf_obj_s;

typedef void (*obj_update_t) (engine_t *, struct wolf_obj_s *);

typedef struct wolf_obj_s {
    uint id;
    sfVector2f pos;
    float y;
    sfVector2f ts;
    sfSprite *spr;
    float dist;
    int entity;
    float scale;
    bool enabled;
    obj_update_t interaction_func;
} wolf_obj_t;

typedef struct {
    obj_update_t func;
    wolf_obj_t *obj;
} obj_interaction_t;

wolf_obj_t *create_obj(
    engine_t *engine,
    wolf_obj_t *obj,
    char *texture_key
);

void process_entity(
    engine_t *engine,
    sfRenderWindow *window,
    entity_t *entity
);
wolf_obj_t *obj_from_sprite_player(
    engine_t *engine,
    char *texture,
    sfVector2f pos,
    obj_update_t interaction
);
void free_enemies(my_vec_t *obj);
void free_enemies_alloc(my_vec_t *obj);
int retreive_obj_from_id(my_vec_t *objs, uint id);

#endif
