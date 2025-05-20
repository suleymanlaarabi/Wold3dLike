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
#include <string.h>

void list_maps(my_vec_t *maps, const char *path)
{
    DIR *dir = opendir(path);
    struct dirent *entry = readdir(dir);
    char map_path[PATH_MAX];
    size_t len = 0;

    my_vec_init(maps, sizeof(map_file_t), 10);
    while (entry != NULL) {
        len = strlen(entry->d_name);
        if (len >= 4 && strcmp(entry->d_name + len - 4, ".wtf") == 0) {
            sprintf(map_path, "%s/%s", path, entry->d_name);
            my_vec_push(maps, &(map_file_t) {
                entry->d_name,
                read_map(map_path)
            });
        }
        entry = readdir(dir);
    }
}
