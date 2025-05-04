/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#ifndef __MY_ENGINE_PREFAB_H__
    #define __MY_ENGINE_PREFAB_H__
    #include "factory.h"

/// -- Button Prefab --
///
/// A simple prefab for an hovered button
///
/// @param(pos)   start position of the sprite entity
/// @param(start) first texture (need to store in asset_server)
/// @param(end)   hovered texture (need to store in asset_server)
///
prefab_t button_prefab(
    sfVector2f pos,
    char *start,
    char *end
);

prefab_t sprite_prefab(
    float x,
    float y,
    char *asset
);

#endif
