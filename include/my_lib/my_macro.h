/*
** EPITECH PROJECT, 2025
** Nom du projet
** File description:
** Description du projet
*/

#ifndef __MY_MACRO__
    #define __MY_MACRO__
    #define ABS(value) ((value) > 0 ? (value) : -(value))

    #define PP_NARG(...) PP_NARG_(__VA_ARGS__, PP_RSEQ_N())
    #define PP_NARG_(...) PP_ARG_N(__VA_ARGS__)
    #define PP_ARG_N(_1, _2, _3, _4, _5, _6, _7, _8, N, ...) N
    #define PP_RSEQ_N 8, 7, 6, 5, 4, 3, 2, 1, 0

    #define PPC(a, b) PPC_(a, b)
    #define PPC_(a, b) a##b

    #define MAP1(m, x) m(x)
    #define MAP2(m, x, ...) m(x), MAP1(m, __VA_ARGS__)
    #define MAP3(m, x, ...) m(x), MAP2(m, __VA_ARGS__)
    #define MAP4(m, x, ...) m(x), MAP3(m, __VA_ARGS__)


    #define MAP5(m, x, ...) m(x), MAP4(m, __VA_ARGS__)
    #define MAP6(m, x, ...) m(x), MAP5(m, __VA_ARGS__)
    #define MAP7(m, x, ...) m(x), MAP6(m, __VA_ARGS__)
    #define MAP8(m, x, ...) m(x), MAP7(m, __VA_ARGS__)

    #define MACRO_MAP(m, ...) PPC(MAP, PP_NARG(__VA_ARGS__))(m, __VA_ARGS__)

#endif
