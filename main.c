#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

#include "functions.h"
#include "root.h"
#include "integral.h"

// абсциссы границ отрезков, содержащих точки пересечения
#define A12 (-2.0)
#define B12 ( 0.0)
#define A13 (-1.0)
#define B13 ( 1.0)
#define A23 ( 0.0)
#define B23 ( 1.0)

/** счетчик количества итераций вычисления абсцисс точек пересечения кривых */
extern int total_root_iterations;

/** Точность вычисления абсцисс точек пересечения кривых (eps1) */
static const double EPS1 = 1e-7;

/** Точность вычисления определенных интегралов по формуле Симпсона (eps2) */
static const double EPS2 =  1e-7;

// функции для дополнительного тестирования
static double t1(double x) { return x * x - 2; }
static double dt1(double x) { return 2 * x; }
static double t2(double x) { return x; }
static double dt2(double x) { return 1.0; }
static double t3(double x) { return 1.0; }
static double dt3(double x) { return 0.0; }

/**
 * Вывод справки по доступным опциям проекта
 *
 * @param prog_name название проекта
 */
static void print_help(const char *prog_name) {
    printf("Использование: %s [опции]\n", prog_name);
    printf("Опции:\n");
    printf("  -h, --help            Показать справку.\n");
    printf("  -r, --roots           Вывести абсциссы точек пересечения кривых.\n");
    printf("  -i, --iterations      Вывести число итераций при поиске корней.\n");
    printf("  -R, --test-root       Протестировать функцию поиска корня root.\n");
    printf("                        Формат: --test-root <F1>:<F2>:<A>:<B>:<EPS>:<REAL_ROOT>\n");
    printf("  -I, --test-integral   Протестировать функцию вычисления интеграла integral.\n");
    printf("                        Формат: --test-integral <F>:<A>:<B>:<EPS>:<REAL_VAL>\n");
}

/**
 * Парсит строку параметров и запускает тест для функции поиска корня root.
 *
 * @param arg Строка параметров теста в формате "F1:F2:A:B:EPS:REAL_ROOT", где:
 * - F1: индекс первой функции (1-6)
 * - F2: индекс второй функции (1-6)
 * - A, B: границы отрезка поиска корня (вещественные числа)
 * - EPS: требуемая точность вычислений (вещественное число)
 * - REAL_ROOT: эталонное значение корня для проверки (вещественное число)
 */
static void run_test_root(const char *arg) {
    int f1_idx, f2_idx;
    double a, b, eps, real_root;

    if (sscanf(arg, "%d:%d:%lf:%lf:%lf:%lf", &f1_idx, &f2_idx, &a, &b, &eps, &real_root) != 6) {
        fprintf(stderr, "Ошибка: неверный формат аргумента для --test-root.\n");
        exit(EXIT_FAILURE);
    }

    afunc *func_f = NULL, *func_g = NULL, *dfunc_f = NULL, *dfunc_g = NULL;

    // Выбор первой функции
    switch (f1_idx) {
        case 1: func_f = f1; dfunc_f = df1; break;
        case 2: func_f = f2; dfunc_f = df2; break;
        case 3: func_f = f3; dfunc_f = df3; break;

        case 4: func_f = t1; dfunc_f = dt1; break;
        case 5: func_f = t2; dfunc_f = dt2; break;
        case 6: func_f = t3; dfunc_f = dt3; break;
        default:
            fprintf(stderr, "Ошибка: неверный индекс функции %d (доступны 1-6).\n", f1_idx);
            exit(EXIT_FAILURE);
    }

    // Выбор второй функции
    switch (f2_idx) {
        case 1: func_g = f1; dfunc_g = df1; break;
        case 2: func_g = f2; dfunc_g = df2; break;
        case 3: func_g = f3; dfunc_g = df3; break;

        case 4: func_g = t1; dfunc_g = dt1; break;
        case 5: func_g = t2; dfunc_g = dt2; break;
        case 6: func_g = t3; dfunc_g = dt3; break;
        default:
            fprintf(stderr, "Ошибка: неверный индекс функции %d (доступны 1-6).\n", f2_idx);
            exit(EXIT_FAILURE);
    }

    double calc_val = root(func_f, func_g, dfunc_f, dfunc_g, a, b, eps);
    double abs_err = fabs(calc_val - real_root);
    double rel_err = abs_err / fabs(real_root);

    printf("Результат тестирования root:\n");
    printf("  Вычислено:    %.10f\n", calc_val);
    printf("  Ожидалось:    %.10f\n", real_root);
    printf("  Абс. ошибка:  %.1e\n", abs_err);
    printf("  Относ. ошибка: %.1e\n", rel_err);
    printf("  Статус:       %s\n", (abs_err <= eps) ? "УСПЕШНО" : "ОШИБКА");
}

/**
 * Парсит строку параметров и запускает тест для функции интегрирования integral.
 *
 * @param arg Строка параметров теста в формате "F:A:B:EPS:REAL_VAL", где:
 * - F: индекс интегрируемой функции (1-6)
 * - A, B: пределы интегрирования (вещественные числа)
 * - EPS: требуемая точность вычисления интеграла (вещественное число)
 * - REAL_VAL: эталонное значение определенного интеграла (вещественное число)
 */
static void run_test_integral(const char *arg) {
    int f_idx;
    double a, b, eps, real_val;

    if (sscanf(arg, "%d:%lf:%lf:%lf:%lf", &f_idx, &a, &b, &eps, &real_val) != 5) {
        fprintf(stderr, "Ошибка: неверный формат аргумента для --test-integral.\n");
        exit(EXIT_FAILURE);
    }

    afunc *func = NULL;
    switch (f_idx) {
        case 1: func = f1; break;
        case 2: func = f2; break;
        case 3: func = f3; break;
        case 4: func = t1; break;
        case 5: func = t2; break;
        case 6: func = t3; break;
        default:
            fprintf(stderr, "Ошибка: неверный индекс функции %d (доступны 1-6).\n", f_idx);
            exit(EXIT_FAILURE);
    }

    double calc_val = integral(func, a, b, eps);
    double abs_err = fabs(calc_val - real_val);
    double rel_err = abs_err / fabs(real_val);

    printf("Результат тестирования integral:\n");
    printf("  Вычислено:    %.10f\n", calc_val);
    printf("  Ожидалось:    %.10f\n", real_val);
    printf("  Абс. ошибка:  %.1e\n", abs_err);
    printf("  Относ. ошибка: %.1e\n", rel_err);
    printf("  Статус:       %s\n", (abs_err <= eps) ? "УСПЕШНО" : "ОШИБКА");
}

int main(int argc, char* argv[]) {
    int opt;
    int show_roots = 0;
    int show_iterations = 0;

    // Описание длинных опций.
    static struct option long_options[] = {
        {"help",          no_argument,       0, 'h'},
        {"roots",         no_argument,       0, 'r'},
        {"iterations",    no_argument,       0, 'i'},
        {"test-root",     required_argument, 0, 'R'},
        {"test-integral", required_argument, 0, 'I'},
        {0, 0, 0, 0}
    };

    // парсинг флагов запроса
    while ((opt = getopt_long(argc, argv, "hriR:I:", long_options, NULL)) != -1) {
        switch (opt) {
            case 'h':
                print_help(argv[0]);
                return EXIT_SUCCESS;
            case 'r':
                show_roots = 1;
                break;
            case 'i':
                show_iterations = 1;
                break;
            case 'R':
                run_test_root(optarg);
                return EXIT_SUCCESS;
            case 'I':
                run_test_integral(optarg);
                return EXIT_SUCCESS;
            default:
                print_help(argv[0]);
                return EXIT_FAILURE;
        }
    }

    // Поиск точек пересечения
    double x13 = root(f1, f3, df1, df3, -2.0, 0.0, EPS1);
    double x23 = root(f2, f3, df2, df3, 0.0, 1.0, EPS1);
    double x12 = root(f1, f2, df1, df2, 1.0, 2.0, EPS1);

    // Вывод вспомогательной информации при наличии флагов
    if (show_roots) {
        printf("Абсциссы точек пересечения кривых:\n");
        printf("  x13 (f1 и f3): %.7f\n", x13);
        printf("  x23 (f2 и f3): %.7f\n", x23);
        printf("  x12 (f1 и f2): %.7f\n", x12);
    }

    if (show_iterations) {
        printf("Общее число итераций при поиске корней: %d\n", total_root_iterations);
    }

    // Вычисление площади фигуры
    // Формула площади: S = S1 - S2 - S3
    // S1: интеграл f1(x) на интервале [x13, x12] (верхняя граница фигуры)
    // S2: интеграл f3(x) на интервале [x13, x23] (левая нижняя граница)
    // S3: интеграл f2(x) на интервале [x23, x12] (правая нижняя граница)
    double s1 = integral(f1, x13, x12, EPS2);
    double s2 = integral(f3, x13, x23, EPS2);
    double s3 = integral(f2, x23, x12, EPS2);

    double total_area = s1 - s2 - s3;

    printf("Площадь фигуры: %.7f\n", total_area);

    return EXIT_SUCCESS;
}