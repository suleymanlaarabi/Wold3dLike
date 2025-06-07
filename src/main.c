/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include <alloca.h>
#include <stddef.h>
#include "engine.h"
#include "scene.h"
#include "settings.h"
#include "music.h"
#include <stdlib.h>
#include <sys/mman.h>
#include "wolf.h"

static void build_scenes(engine_t *engine)
{
    BUILD_SCENE(engine, game);
    BUILD_SCENE(engine, maps);
    BUILD_SCENE(engine, editmap);
    BUILD_SCENE(engine, menu);
    BUILD_SCENE(engine, settings);
    BUILD_SCENE(engine, game_over);
    BUILD_SCENE(engine, win_screen);
    BUILD_SCENE(engine, inventory);
    SET_SCENE(engine, menu);
}


int main(int argc, char **argv)
{
    network_thread_t threads = {0};
    wolf_app_t app = {0};
    engine_t *engine = create_engine("The Wolf3D", "./assets/ui/icon.png");

    create_sounds(engine);
    init_args(&app, argc, argv);
    insert_asset(engine);
    build_scenes(engine);
    threads = launch_network_threads(engine, app);
    run_engine(engine);
    sfThread_terminate(threads.client);
    if (app.is_server)
        sfThread_terminate(threads.server);
    clear_threads(&threads);
    return 0;
}
