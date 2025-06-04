/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_COMMANDS_H_
    #define __WOLF_COMMANDS_H_
    #include "engine.h"
    #include "obj.h"


command_t destroy_entity_command(
    uint index
);
command_t destroy_obj_command(
    wolf_obj_t *obj
);
#endif
