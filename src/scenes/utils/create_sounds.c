/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** create_sounds
*/

#include "engine.h"
#include <SFML/Audio/Music.h>

void create_sounds(engine_t *engine)
{
    ADD_SOUND(engine, gun_shot, "./assets/sounds/gun_shot.ogg");
    ADD_SOUND(engine, menu_music, "./assets/sounds/music_menu");
    ADD_SOUND(engine, game_music, "./assets/sounds/game_music.mp3");
    ADD_SOUND(engine, game_over_music, "./assets/sounds/game_over.mp3");
    ADD_SOUND(engine, win_music, "./assets/sounds/win.mp3");
}
