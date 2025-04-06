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
#include "assets.h"
#include "vec.h"

static void add_ressources(engine_t *engine)
{
    TEXTURES_ARRAY(
        TEXTURE_ENTRY(ButtonText, "./assets/ui/ButtonText.png"),
        TEXTURE_ENTRY(Play, "./assets/ui/Play.png"),
        TEXTURE_ENTRY(Home, "./assets/ui/Home.png"),
        TEXTURE_ENTRY(Settings, "./assets/ui/Settings.png"),
        TEXTURE_ENTRY(Reset, "./assets/ui/Reset.png"),
        TEXTURE_ENTRY(Increase, "./assets/ui/Increase.png"),
        TEXTURE_ENTRY(Decrease, "./assets/ui/Decrease.png"),
        TEXTURE_ENTRY(Grid, "./assets/ui/Grid.png"),
        TEXTURE_ENTRY(Background, "./assets/Background.png"),
        TEXTURE_ENTRY(Circle, "./assets/ui/Circle.png"),
        TEXTURE_ENTRY(TextBox, "./assets/ui/TextBox.png"),
        TEXTURE_ENTRY(Save, "./assets/ui/Save.png"),
        TEXTURE_ENTRY(Close, "./assets/ui/Close.png"),
        TEXTURE_ENTRY(StartButton, "./assets/ui/Start.png"),
        TEXTURE_ENTRY(StartButtonHover, "./assets/ui/hover/Start_hover.png")
    );
    add_textures(engine, textures);
    ADD_FONT(engine, Roboto, "./assets/fonts/Roboto.ttf");
    ADD_SOUND(engine, Button, "./assets/sounds/button-sound.mp3");
}

int main(void)
{
    engine_t *engine = create_engine();

    add_ressources(engine);
    BUILD_SCENE(engine, menu);
    SET_SCENE(engine, menu);
    run_engine(engine);
    return 0;
}
