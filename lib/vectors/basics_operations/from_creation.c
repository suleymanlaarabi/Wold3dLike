/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "vectors.h"
#include <SFML/System/Vector2.h>
#include <math.h>

// RAD ANGLE
sfVector2f direction_from_rad_angle(float angle)
{
    return (sfVector2f) {
        .x = cosf(angle),
        .y = sinf(angle)
    };
}
