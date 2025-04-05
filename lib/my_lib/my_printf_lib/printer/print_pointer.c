/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** print_float
*/

#include <stddef.h>
#include "my_printf.h"
#include "my.h"

void print_pointer(va_list args, ca_params_t params)
{
    my_putchar('0');
    my_putchar('x');
    print_long_hexa(args, params);
}
