/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** source file
*/

float clampf(float n, float min, float max)
{
    if (n <= min) {
        n = min;
    } else if (n >= max) {
        n = max;
    }
    return n;
}
