/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"

void get_random_house_dimensions(
    int *width,
    int *height
)
{
    *width = 3 + rand() % 6;
    *height = 3 + rand() % 6;
}

void get_random_house_position(
    int size,
    sfVector2i wh,
    int *x,
    int *y
)
{
    *x = 2 + rand() % (size - wh.x - 3);
    *y = 2 + rand() % (size - wh.y - 3);
}

int try_place_house(wolf_map_t *map, int size)
{
    int width;
    int height;
    int x;
    int y;

    get_random_house_dimensions(&width, &height);
    get_random_house_position(size, VECI(width, height), &x, &y);
    if (can_place_house(map, VECI(x, y), VECI(width, height))) {
        place_house(map, VECI(x, y), VECI(width, height));
        return 1;
    }
    return 0;
}

void generate_houses(wolf_map_t *map)
{
    int size = map->len_x;
    int nh = size / 10 + rand() % (size / 5);
    int ma = 100;
    int house_ok = 0;

    for (int attempt = 0; attempt < ma && house_ok < nh; attempt++) {
        if (try_place_house(map, size)) {
            house_ok++;
            attempt = 0;
        }
    }
}
