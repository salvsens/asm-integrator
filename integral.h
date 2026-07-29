#ifndef INTEGRAL_H
#define INTEGRAL_H

#include "functions.h"

#include <math.h>

/**
 * Вычисляет значения интеграла от f(x) на отрезке [a; b].
 *
 * @param f Указатель на функцию f(x)
 * @param a Левая граница отрезка
 * @param b Правая граница отрезка
 * @param eps Необходимя точность вычислений
 * @return Значения интеграла от f(x) на отрезке [a; b]
 */
double integral(afunc *f, double a, double b, double eps);

#endif
