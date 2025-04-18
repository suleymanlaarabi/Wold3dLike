/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** bouncing_factory
*/

#include "engine.h"
#include "factory.h"
#include "factory_bouncing.h"
#include "my.h"
#include "features/ui_features.h"

static void add_bouncing_data(
    NOUSED engine_t *engine,
    entity_t *entity,
    float *scale_factor
)
{
    add_bouncing_func(entity, scale_factor);
}

entity_factory_t factory_bouncing(float scale_factor)
{
    return new_factory(SIZED_PTR(scale_factor), add_bouncing_data);
}
