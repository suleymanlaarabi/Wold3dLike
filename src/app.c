/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "wolf.h"
#include <string.h>

void init_args(wolf_app_t *app, int argc, char **argv)
{
    app->is_server = false;
    for (int i = 0; i < argc; i++) {
        if (!strcmp(argv[i], "--server")) {
            app->is_server = true;
        }
    }
}
