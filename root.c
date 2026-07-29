#include "root.h"

/** счетчик количества итераций при вычислении точки пересечения */
int total_root_iterations = 0;


double root(afunc* f, afunc* g, afunc* df, afunc* dg, double a, double b, double eps) {
    double x_chord, x_tangent;
    int is_f_minus_g_increasing = ((f(a) - g(a)) < 0);

    // проверка положения графика относительно хорды в середине отрезка
    double mid = (a + b) / 2.0;
    double f_mid = f(mid) - g(mid);
    double chord_mid = ((f(a) - g(a)) + (f(b) - g(b))) / 2.0;
    int is_above_chord = (f_mid > chord_mid);

    // Знак F' * F''
    int sign_f_sec_derivative = 1;
    if ((is_f_minus_g_increasing && is_above_chord) || (!is_f_minus_g_increasing && !is_above_chord)) {
        sign_f_sec_derivative = -1;
    }

    while (fabs(b - a) > eps) {
        ++total_root_iterations;
        double F_a = f(a) - g(a);
        double F_b = f(b) - g(b);

        if (sign_f_sec_derivative > 0) {
            // Тангенс в b, Хорда в a
            double dF_b = df(b) - dg(b);
            x_tangent = b - F_b / dF_b;
            x_chord = a - F_a * (b - a) / (F_b - F_a);

            a = x_chord;
            b = x_tangent;
        } else {
            double dF_a = df(a) - dg(a);
            x_tangent = a - F_a / dF_a;
            x_chord = b - F_b * (b - a) / (F_b - F_a);

            a = x_tangent;
            b = x_chord;
        }
    }

    return (a + b) / 2.0;
}