/*
** EPITECH PROJECT, 2025
** secured
** File description:
** hastable source file
*/

#include "hashtable.h"
#include <limits.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdint.h>

uint32_t hash(const char *key, uint32_t len)
{
    uint32_t hash = len * len;

    for (uint32_t i = 0; key[i] != '\0'; i++) {
        hash = (hash * 21) + (uint8_t)key[i];
    }
    return hash;
}
