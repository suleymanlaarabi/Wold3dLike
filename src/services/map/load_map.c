/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"
#include <SFML/System.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "fcntl.h"

static bool read_map_length(
    wolf_map_t *map,
    int fd
)
{
    if (read(fd, &map->len_x, sizeof(int)) < (long) sizeof(int))
        return false;
    if (read(fd, &map->len_y, sizeof(int)) < (long) sizeof(int))
        return false;
    return true;
}

static bool read_map_row(
    wolf_map_t *map,
    int index,
    int fd
)
{
    if (read(fd, map->map[index], sizeof(int) * (map->len_x - 1)))
        return true;
    return false;
}

static bool read_map_content(
    wolf_map_t *map,
    int fd
)
{
    map->map = malloc(sizeof(int *) * map->len_y);
    for (int y = 0; y < map->len_y; y++) {
        map->map[y] = malloc(sizeof(int) * map->len_x);
        if (!read_map_row(map, y, fd))
            return false;
    }
    return true;
}

bool load_map_from_file(wolf_map_t *map, const char *path)
{
    int fd = open(path, O_RDONLY);

    if (fd == -1)
        return false;
    if (!read_map_length(map, fd)) {
        puts("err");
        close(fd);
        return false;
    }
    if (!read_map_content(map, fd)) {
        close(fd);
        return false;
    }
    return true;
}
