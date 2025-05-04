/*
** EPITECH PROJECT, 2025
** secured
** File description:
** hastable header file
*/

#ifndef MY_ARRAY_H
    #define MY_ARRAY_H
    #include <stdbool.h>
    #include <stddef.h>
    #include <sys/types.h>

char **cut_array_str(char **array, uint start, uint end);
int find_in_array_str(char **array, char *src);
void print_str_array(char **array);
char **dup_str_array(char **array);
uint array_size(char **array);
char **trime_all(char **array);
int **dup_int_array(int **array, int len_y, int len_x);

#endif
