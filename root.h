#ifndef ROOT_H
#define ROOT_H

#include "functions.h"

#include <math.h>

/**
 * Вычисляет корень уравнения методом хорд и касательных.
 *
 * @param f  Указатель на функцию f(x)
 * @param g  Указатель на функцию g(x)
 * @param df Указатель на производную функции f(x)
 * @param dg Указатель на производную функции g(x)
 * @param a  Левая граница отрезка
 * @param b  Правая граница отрезка
 * @param eps Необходимя точность вычислений
 * @return   Приближенное значение корня
 */
double root(afunc* f, afunc* g, afunc* df, afunc* dg, double a, double b, double eps);

#endif
