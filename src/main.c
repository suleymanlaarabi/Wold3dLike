/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "engine.h"
#include "scene.h"

int main(void)
{
    engine_t *engine = create_engine();

    ADD_TEXTURE(engine, background, "./assets/ui/Background.png");
    ADD_TEXTURE(engine, gun, "./assets/m4.png");
    BUILD_SCENE(engine, game);
    BUILD_SCENE(engine, menu);
    SET_SCENE(engine, game);
    run_engine(engine);
    return 0;
}
