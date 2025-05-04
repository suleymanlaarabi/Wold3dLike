/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include <stddef.h>
#include "engine.h"
#include "scene.h"
#include <sys/mman.h>


int main(void)
{
    engine_t *engine = create_engine("The Wolf3D", "./assets/ui/icon.png");

    ADD_FONT(engine, arial, "./assets/fonts/arial.ttf");
    ADD_SOUND(engine, gun_shot, "./assets/sounds/gun_shot.ogg");
    BUILD_SCENE(engine, game);
    BUILD_SCENE(engine, editmap);
    BUILD_SCENE(engine, menu);
    SET_SCENE(engine, menu);
    run_engine(engine);
    return 0;
}
