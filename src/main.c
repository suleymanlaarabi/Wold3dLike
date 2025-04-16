/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/Texture.h>
#include <stddef.h>
#include "engine.h"
#include "scene.h"

int main(void)
{
    engine_t *engine = create_engine("The Wolf3D");

    BUILD_SCENE(engine, game);
    BUILD_SCENE(engine, menu);
    SET_SCENE(engine, menu);
    run_engine(engine);
    return 0;
}
