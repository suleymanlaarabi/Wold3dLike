/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __MY_ENGINE_H__
    #define __MY_ENGINE_H__
    #include <SFML/Graphics.h>
    #include <SFML/System.h>
    #include <SFML/Window.h>
    #include "vec.h"
    #include "my.h"
    #include "hashtable.h"
    #define VIDEO_MODE ((sfVideoMode) {1920, 1080, 32})
    #define TO_RAD(x) (0.017453292f * (x))
    #define TO_DEG(x) ((x) * 57.295779513f)
    #define VOID(e) (void *) e
    #define ALLOC_STRUCT(st) alloc_struct((void *) &SIZED_PTR(st))

    #define CREATE_TEXTURE(p) sfTexture_createFromFile(p, NULL)
    #define CREATE_SOUND(p) sfMusic_createFromFile(p)

    #define ADD_RES(e, k, n, v) ht_insert(e->asset_server.k, n, v)
    #define ADD_TEXTURE(e, n, p) ADD_RES(e, textures, #n, CREATE_TEXTURE(p))
    #define ADD_SOUND(e, n, p) ADD_RES(e, sounds, #n, CREATE_SOUND(p))
    #define ADD_FONT(e, n, p) ADD_RES(e, fonts, #n, sfFont_createFromFile(p))

    #define ADD_SCENE(e, k, v) ht_insert(e->scenes, #k, v)
    #define SET_SCENE(e, k) e->current_scene = GET(e->scenes, #k)
    #define GET_TEXTURE(e, p) GET(e->asset_server.textures, #p)
    #define GET_SOUND(e, p) GET(e->asset_server.sounds, #p)
    #define GET_FONT(e, p) GET(e->asset_server.fonts, #p)
    #define NEXT_ENTITY(scene) my_vec_emplace(&scene->entities)
    #define VECF(x, y) ((sfVector2f) {(float) x, (float) y})
    #define VECI(x, y) ((sfVector2i) {(int) x, (int) y})
    #define VECF_SPLAT(x) VECF(x, x)
    #define VECF_ZERO VECF_SPLAT(0)
    #define ENTITY(s) NEXT_ENTITY(s)
    #define VECPUSH(t, e, ...) my_vec_push(&e, &(t) __VA_ARGS__ )
    #define VP VECPUSH
    #define ADD_EVENT(s, k, ...) VP(event_t, s->events_list[k], __VA_ARGS__)
    #define ENT_ARG(s, e, t) NEXT_ENTITY(s), GET_TEXTURE(e, t)
    #define CSE create_sprite_entity
    #define CSB create_scene_button
    #define AUTO_SPRITE(t) SPRITE_ENTITY(engine, scene, t)
    #define SPRITE_ENTITY(e, s, t) CSE(ENTITY(s), GET_TEXTURE(e, t), NULL)
    #define SCENE_BUTTON(s, e, k, v) CSB(ENTITY(s), GET_TEXTURE(e, k), v)
    #define DB default_button
    #define AC add_clickable
    #define CLICKABLE_DATA(p, t, f, d) DB(AC(AUTO_SPRITE(t), f, d), p)
    #define CLICKABLE(p, t, f) DB(add_clickable(AUTO_SPRITE(t), f, NULL), p)
    #define BETWEEN(v, x, y) (v > x || v < y)
    #define BTWAND(v, x, y) (v > x && v < y)
    #define BUILD_SCENE(e, b) add_scene((void *) b, #b, e)

struct scene_s;
struct entity_s;
struct engine_s;

typedef void (*free_t)(void *);

typedef void (*command_func_t)(struct engine_s *, void *);

typedef void (*add_scene_t)(struct engine_s *, struct scene_s *);

typedef void (*event_func_t)(struct engine_s *, sfEvent *, void *);

typedef void (*feature_update_t)(
    struct engine_s *,
    struct entity_s *,
    void *
);
typedef void (*scene_func_t)(
    struct engine_s *,
    struct scene_s *scene
);
typedef void (*entity_update_t)(
    struct engine_s *,
    struct entity_s *
);


typedef struct {
    feature_update_t update;
    void *data;
    free_t free_func;
} feature_t;

typedef enum {
    ENTITY_NONE,
    ENTITY_SPRITE,
    ENTITY_CIRCLE_SHAPE
} entity_type_t;

typedef union {
    sfSprite *sprite;
    sfCircleShape *circle;
} entity_element_t;

typedef enum {
    TILED_SPRITE,
} mapped_feature_t;

typedef struct entity_s {
    feature_t *mapped_features[8];
    entity_type_t type;
    entity_element_t element;
    my_vec_t features;
    entity_update_t update;
    entity_update_t th_update;
    void *data;
    free_t free_func;
} entity_t;

typedef struct {
    struct engine_s *engine;
    entity_t *entity;
    uint len;
} th_process_t;

typedef my_vec_t entity_collection_t;

typedef struct {
    command_func_t func;
    void *data;
} command_t;

typedef struct {
    void (*func) (struct engine_s *engine, void *data);
    void *data;
} event_t;

typedef struct {
    float duration;
    bool loop;
} job_t;

typedef struct {
    event_func_t func;
    void *data;
} event_handler_t;

typedef struct scene_s {
    my_vec_t entities;
    my_vec_t events_list[sfKeyCount];
    scene_func_t update;
    scene_func_t start;
    scene_func_t exit;
    void *data;
    free_t free_func;
    my_vec_t event_handlers[sfEvtCount];
} scene_t;

typedef struct {
    void (*free_func) (void *);
    void *value;
} asset_entry_t;

typedef struct {
    hashtable_t *textures;
    hashtable_t *sounds;
    hashtable_t *fonts;
    hashtable_t *assets;
} asset_server_t;

void push_asset(
    asset_server_t *server,
    const char *id,
    void *element,
    void *free_func
);

typedef struct {
    sfCursor *hovered;
    sfCursor *normal;
    sfCursor *text;
} cursor_t;

typedef struct engine_s {
    hashtable_t *entity_map;
    cursor_t available_cursor;
    scene_t *current_scene;
    scene_t *sub_scene;
    hashtable_t *scenes;
    asset_server_t asset_server;
    sfRenderWindow *window;
    float delta_time;
    sfVector2i mouse_pos;
    bool mouse_left;
    my_vec_t commands_pool;
    sfEvent evt;
} engine_t;

typedef struct {
    sfClock *clock;
    engine_t *engine;
} engine_runnable_t;

engine_t *create_engine(char *title, char *icon_path);
engine_runnable_t *create_ctx_engine(void);
void free_engine(engine_t *engine);
void run_engine(engine_t *engine);
void update_engine(engine_runnable_t *ctx);

scene_t *create_scene(scene_func_t update);
void free_scene(scene_t *scene);
void add_scene(add_scene_t scene_builder, char *key, engine_t *engine);
void add_event(
    scene_t *scene,
    sfKeyCode key,
    void *func,
    void *data
);
void add_event_handler(
    scene_t *scene,
    sfEventType type,
    void (*func) (engine_t *, sfEvent *evt, void *),
    void *data
);

entity_t *create_entity(entity_t *entity, entity_update_t update);
entity_t *create_sprite_entity(
    entity_t *entity,
    sfTexture *texture,
    entity_update_t update
);
void free_entity(entity_t *entity);
entity_t *get_mapped_entity(engine_t *engine, const char *key);
void map_entity(engine_t *engine, entity_t *entity, const char *key);

feature_t *create_feature(
    feature_t *feature,
    feature_update_t update,
    void *data
);
void free_feature(feature_t *feature);
void map_feature(entity_t *entity, mapped_feature_t type, feature_t *feature);
feature_t *get_mapped_feature(entity_t *entity, mapped_feature_t type);


void free_asset_server(asset_server_t *server);
asset_server_t *create_asset_server(asset_server_t *server);
void *get_asset(
    engine_t *engine,
    char *id
);

#endif
