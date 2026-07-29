#include "integral.h"

/**
 * @brief Вспомогательная функция для численного интегрирования по формуле Симпсона (парабол).
 *
 * Вычисляет приближенное значение определенного интеграла функции f на отрезке [a, b]
 * с фиксированным числом шагов разбиения сетки.
 *
 * @param f      Указатель на интегрируемую вещественную функцию одной переменной
 * @param a      Нижний предел интегрирования
 * @param b      Верхний предел интегрирования
 * @param steps  Количество шагов разбиения сетки (строго четное число)
 * @return       Приближенное значение интеграла на данной сетке
 */
static double calc_simpson(afunc* f, double a, double b, int steps) {
    double h = (b - a) / steps;
    double sum_even = 0, sum_odd = 0;

    for (int i = 1; i <= steps / 2; ++i) {
        sum_odd += f(a + (2 * i - 1) * h);
    }
    for (int i = 1; i <= steps / 2 - 1; ++i) {
        sum_even += f(a + 2 * i * h);
    }

    return (h / 3) * (f(a) + 4 * sum_odd + 2 * sum_even + f(b));
}

double integral(afunc *f, double a, double b, double eps) {
    int n = 10;
    double I_n = 0, I_2n = 0;

    I_2n = calc_simpson(f, a, b, n);
    do {
        I_n = I_2n;
        n *= 2;
        I_2n = calc_simpson(f, a, b, n);
    }  while ((1. / 15.) * fabs(I_n - I_2n) >= eps);

    return I_2n;
}