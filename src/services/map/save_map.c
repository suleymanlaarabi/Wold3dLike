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

static bool save_map_length(
    wolf_map_t *map,
    int fd
)
{
    if (write(fd, &map->len_x, sizeof(int)) < (long) sizeof(int))
        return false;
    if (write(fd, &map->len_y, sizeof(int)) < (long) sizeof(int))
        return false;
    return true;
}

static bool save_map_row(
    wolf_map_t *map,
    int index,
    int fd
)
{
    if (write(fd, map->map[index], sizeof(int) * (map->len_x - 1)))
        return true;
    return false;
}

static bool save_map_content(
    wolf_map_t *map,
    int fd
)
{
    for (int i = 0; i < map->len_y; i++) {
        if (!save_map_row(map, i, fd))
            return false;
    }
    return true;
}

bool save_map_file(wolf_map_t *map, const char *path)
{
    int fd = open(path, O_CREAT | O_WRONLY, 0755);

    if (fd == -1)
        return false;
    if (!save_map_length(map, fd)) {
        close(fd);
        return false;
    }
    if (!save_map_content(map, fd)) {
        close(fd);
        return false;
    }
    close(fd);
    return true;
}
