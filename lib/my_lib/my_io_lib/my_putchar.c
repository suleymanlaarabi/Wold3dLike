/*
** EPITECH PROJECT, 2025
** Nom du projet
** File description:
** Description du projet
*/

#include <unistd.h>
#include "my.h"

int my_putchar(char c)
{
    write(1, &c, 1);
    return 1;
}
