/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"
#include <SFML/System/Vector2.h>
#include <stdbool.h>
#include <stddef.h>
#include <unistd.h>
#include "fcntl.h"

static bool load_map_length(
    wolf_map_t *map,
    int fd
)
{
    if (read(fd, &map->len_x, sizeof(int)) < 1)
        return false;
    if (read(fd, &map->len_y, sizeof(int)) < 1)
        return false;
    return true;
}

static bool read_map_row(
    wolf_map_t *map,
    int index,
    int fd
)
{
    if (read(fd, map->map[index], sizeof(int) * map->len_x) > (long) sizeof(int) * map->len_x)
        return true;
    return false;
}

static bool load_map_content(
    wolf_map_t *map,
    int fd
)
{
    for (int i = 0; i < map->len_y; i++) {
        if (!read_map_row(map, i, fd))
            return false;
    }
    return true;
}

static bool map_loading(
    wolf_map_t *map,
    int fd
)
{
    if (!load_map_length(map, fd))
        return false;

}

bool save_map_file(wolf_map_t *map, const char *path)
{
    int fd = open(path, O_RDONLY);

    if (fd == -1)
        return false;

}
