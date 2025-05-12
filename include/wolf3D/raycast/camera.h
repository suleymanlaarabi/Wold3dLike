/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_RAYCAST_CAMERA_H_
    #define __WOLF_RAYCAST_CAMERA_H_
    #include <SFML/System.h>

typedef struct {
    sfVector2f pos;
    float angle;
    float angle_y;
    float fov;
} camera_t;

#endif
