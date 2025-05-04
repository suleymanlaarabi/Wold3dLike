/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"
#include "scene.h"
#include "vec.h"
#include <dirent.h>
#include <linux/limits.h>
#include <stdio.h>

void list_maps(my_vec_t *maps, const char *path)
{
    my_vec_init(maps, sizeof(map_file_t), 10);
    DIR *dir = opendir(path);
    struct dirent *entry = readdir(dir);
    char map_path[PATH_MAX];

    while (entry != NULL) {
        sprintf(map_path, "%s/%s", path, entry->d_name);
        my_vec_push(maps, &(map_file_t) {
            .name = entry->d_name,
            .map = read_map(map_path)
        });
        entry = readdir(dir);
    }
}
