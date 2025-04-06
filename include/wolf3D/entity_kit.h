/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#ifndef __GAME_ENTITY_KIT_H__
    #define __GAME_ENTITY_KIT_H__
    #include "engine.h"

entity_t *create_background_entity(
    scene_t *scene,
    sfTexture *texture
);
entity_t *create_button_entity(
    scene_t *scene,
    sfTexture *texture
);

#endif
