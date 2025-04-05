/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** print_float
*/

#include <stdarg.h>
#include <stddef.h>
#include "my_printf.h"

void put_total(va_list args, ca_params_t params)
{
    int *total = va_arg(args, int *);

    *total = *params.total;
}
