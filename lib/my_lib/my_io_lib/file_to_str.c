/*
** EPITECH PROJECT, 2024
** Nom du projet
** File description:
** Description du projet
*/

#include "../include/my.h"
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

char *file_to_str(char *path)
{
    char *content = NULL;
    struct stat info;
    int fd = open(path, O_RDONLY);

    stat(path, &info);
    content = malloc(sizeof(char) * (info.st_size + 1));
    read(fd, content, info.st_size);
    content[info.st_size] = '\0';
    return content;
}
