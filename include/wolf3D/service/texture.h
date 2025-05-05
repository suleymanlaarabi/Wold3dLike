/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __GAME_TEXTURE_SERVICE_H_
    #define __GAME_TEXTURE_SERVICE_H_
    #include <SFML/Graphics.h>
    #include <sys/types.h>
    #include <stdbool.h>

const sfUint8 *pixels_from_texture_col(sfTexture *texture, uint col);

#endif
