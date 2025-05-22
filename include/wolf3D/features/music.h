/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** music
*/

#ifndef INCLUDED_MUSIC_H
    #define INCLUDED_MUSIC_H
    #include "engine.h"
    #include <SFML/Audio/Types.h>

void create_sounds(engine_t *engine);
void play_music_without_interup(sfMusic *music, uint volume);

#endif
