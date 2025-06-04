/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** play_music_without_interuption
*/

#include <SFML/Audio.h>
#include <SFML/Config.h>
#include <sys/types.h>

void play_music_without_interup(sfMusic *music, uint volume)
{
    sfMusic_setVolume(music, volume);
    sfMusic_play(music);
    sfMusic_setLoop(music, sfTrue);
}
