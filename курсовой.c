#define _CRT_SECURE_NO_WARNINGS // отключает предупреждения MSVC для scanf/fopen и др.
#define _USE_MATH_DEFINES // подключает константы вроде M_PI из math.h в MSVC
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

// прототипы функций

double F1(double x); // первая функция
double F2(double x); // вторая функция
void prep_graph(double xn, double xk, double (*fn)(double), int func_choice,
                double vals[60]); // подготовка значений графика
void group_mas(double arr[], int n); // перестановка элементов массива по группам

int main() {
    setlocale(LC_ALL, "Russian");
    printf(" ---------------------------- \n");
    printf("|   Курсовой проект по ОПиА  |\n");
    printf("| выполнила:                 |\n");
    printf("| Шачкова Дарья Геннадьевна  |\n");
    printf("| группа бИД-262             |\n");
    printf(" ----------------------------\n");

    int choice_1 = 0; // выбор в главном меню
    int choice_2 = 0; // выбор в меню функций
    int a; // тип промежутка
    int ok_in; // количество успешно прочитанных значений scanf
    double res; // результат вычисления
    double x; // значение x
    double h; // шаг
    double xn; // начало интервала
    double xk; // конец интервала
    double (*fn)(double) = NULL; // указатель на выбранную функцию

    do {
        printf("\n   Меню:\n");
        printf("1. Работа с математическими функциями\n");
        printf("2. Индивидуальное задание (массив)\n");
        printf("3. Выход\n");
        printf("   Выберите действие: ");
        ok_in = scanf("%d", &choice_1);
        if (ok_in != 1) {
            while (getchar() != '\n');
            printf("   Ошибка ввода, введите число от 1 до 3.\n");
            choice_1 = 0;
            continue;
        }

        if (choice_1 == 1) {
            do {
                printf("\n   Действия с математическими функциями:\n");
                printf("Функции:\nF1(x) = sin(pi*x)/x - 2*cos(2*pi*x)\nF2(x) = ln(1+u^2)+cos(u) где u = x^2 - 2x при x < 1 и u = sqrt(x+3) при x >= 1\n");
                printf("1. Найти F1(x)\n");
                printf("2. Найти F2(x)\n");
                printf("3. Вычислить F1(x) на заданном интервале\n");
                printf("4. Вычислить F2(x) на заданном интервале\n");
                printf("5. Построить график\n");
                printf("6. Расчёт по набору аргументов\n");
                printf("7. Назад\n");
                printf("   Выберите номер действия: ");
                ok_in = scanf("%d", &choice_2);
                if (ok_in != 1) {
                    while (getchar() != '\n');
                    printf("   Ошибка ввода, выберите пункт от 1 до 7.\n");
                    choice_2 = 0;
                    continue;
                }

                // пункты 1-2: расчёт в одной точке
                if (choice_2 == 1 || choice_2 == 2) {
                    if (choice_2 == 1)
                        fn = F1;
                    else fn = F2;

                    printf("   Введите значение x: ");
                    ok_in = scanf("%lf", &x);
                    if (ok_in != 1) {
                        while (getchar() != '\n');
                        printf("   Ошибка ввода x.\n");
                        continue;
                    }

                    if (choice_2 == 1 && x == 0.0) {
                        printf("   При x = 0 деление на ноль, значение не определено.\n");
                    }
                    else {
                        res = fn(x);
                        if (choice_2 == 1) {
                            printf("   F1(%.2lf) = %.2lf\n", x, res);
                        }
                        else {
                            printf("   F2(%.2lf) = %.2lf\n", x, res);
                        }
                    }
                }
                // пункты 3-4: таблица значений на интервале
                else if (choice_2 == 3 || choice_2 == 4) {
                    if (choice_2 == 3) {
                        fn = F1;
                    }
                    else {
                        fn = F2;
                    }

                    printf("   Введите начало и конец интервала: ");
                    ok_in = scanf("%lf %lf", &xn, &xk);
                    if (ok_in != 2) {
                        while (getchar() != '\n');
                        printf("   Ошибка ввода границ интервала.\n");
                        continue;
                    }
                    if (xn >= xk) {
                        printf("   Начало интервала должно быть меньше конца.\n");
                        continue;
                    }

                    printf("   Введите шаг h: ");
                    ok_in = scanf("%lf", &h);
                    if (ok_in != 1) {
                        while (getchar() != '\n');
                        printf("   Ошибка ввода шага h.\n");
                        continue;
                    }
                    if (h <= 0) {
                        printf("   Шаг h должен быть больше нуля.\n");
                        continue;
                    }

                    // диалог выбора промежутка в main
                    printf("   Выберите тип промежутка:\n");
                    printf("   1. Отрезок [%.2lf, %.2lf]\n", xn, xk);
                    printf("   2. Полуинтервал (%.2lf, %.2lf]\n", xn, xk);
                    printf("   3. Полуинтервал [%.2lf, %.2lf)\n", xn, xk);
                    printf("   4. Интервал (%.2lf, %.2lf)\n", xn, xk);
                    printf("   Ваш выбор: ");
                    ok_in = scanf("%d", &a);
                    if (ok_in != 1) {
                        while (getchar() != '\n');
                        printf("   Ошибка ввода типа промежутка.\n");
                        continue;
                    }
                    if (a < 1 || a > 4) {
                        printf("   Нужно выбрать вариант от 1 до 4.\n");
                        continue;
                    }

                    puts("---------------------");
                    puts("|    x    |  F(x)   |");
                    puts("---------------------");

                    int start_k = (a == 2 || a == 4) ? 1 : 0;
                    int steps = (int)((xk - xn) / h + 1e-9);

                    for (int k = start_k; k <= steps; k++) {
                        double i = xn + k * h;
                        if (i > xk + 1e-9) {
                            break;
                        }
                        if (fabs(i - xk) < 1e-9 && (a == 3 || a == 4)) {
                            break;
                        }

                        if (choice_2 == 3 && fabs(i) < 1e-9) {
                            printf("| %7.4lf | ОШИБКА  |\n", i);
                        }
                        else {
                            res = fn(i);
                            printf("| %7.4lf | %7.4lf |\n", i, res);
                        }
                    }
                    puts("---------------------");
                }
                // пункт 5: график
                else if (choice_2 == 5) {
                    int func_choice; // какую функцию строить
                    printf("   Какую функцию строить? (1 - F1, 2 - F2): ");
                    ok_in = scanf("%d", &func_choice);
                    if (ok_in != 1) {
                        while (getchar() != '\n');
                        printf("   Ошибка ввода выбора функции.\n");
                        continue;
                    }
                    if (func_choice != 1 && func_choice != 2) {
                        printf("   Выберите 1 или 2.\n");
                        continue;
                    }

                    if (func_choice == 1) {
                        fn = F1;
                    }
                    else {
                        fn = F2;
                    }

                    printf("   Введите начало и конец интервала: ");
                    ok_in = scanf("%lf %lf", &xn, &xk);
                    if (ok_in != 2) {
                        while (getchar() != '\n');
                        printf("   Ошибка ввода границ интервала.\n");
                        continue;
                    }
                    if (xn >= xk) {
                        printf("   Начало интервала должно быть меньше конца.\n");
                        continue;
                    }

                    int width = 60; // ширина поля
                    int height = 20; // высота поля
                    double vals[60]; // одно значение функции для каждого столбца
                    double y_min = 1000000.0; // минимум по Y
                    double y_max = -1000000.0; // максимум по Y

                    prep_graph(xn, xk, fn, func_choice, vals);

                    for (int j = 0; j < width; j++) {
                        double sy = vals[j];
                        if (sy == sy) {
                            if (sy < y_min) y_min = sy;
                            if (sy > y_max) y_max = sy;
                        }
                    }

                    if (y_min > y_max) {
                        y_min = -5.0;
                        y_max = 5.0;
                    }
                    else if (y_max - y_min < 0.0001) {
                        y_min -= 1.0;
                        y_max += 1.0;
                    }
                    else {
                        double delta = 0.1 * (y_max - y_min); // небольшой отступ сверху и снизу
                        y_min -= delta;
                        y_max += delta;
                    }

                    int has_y_axis = (xn <= 0.0 && xk >= 0.0);
                    int y_axis_col = -1;
                    if (has_y_axis) {
                        double pos = (0.0 - xn) / (xk - xn) * (width - 1);
                        y_axis_col = (int)(pos + (pos >= 0.0 ? 0.5 : -0.5));
                    }

                    double row_step = (y_max - y_min) / (height - 1);
                    double half_row = row_step * 0.5;

                    printf("\n--- ГРАФИК ---\n");
                    printf("\nГрафик F%d на интервале [%.2lf, %.2lf]\n", func_choice, xn, xk);

                    for (int i = 0; i < height; i++) {
                        double current_y = y_max - row_step * i;
                        double y_low = current_y - half_row;
                        double y_high = current_y + half_row;
                        int is_x_axis = (0.0 >= y_low && 0.0 <= y_high);

                        for (int j = 0; j < width; j++) {
                            int is_y_axis = (has_y_axis && j == y_axis_col);
                            double y1 = vals[j];
                            double y2 = (j + 1 < width) ? vals[j + 1] : y1;
                            int ok1 = (y1 == y1); // проверка, что не NAN
                            int ok2 = (y2 == y2);
                            int is_point = 0;

                            if (ok1 && ok2) {
                                double seg_min = (y1 < y2) ? y1 : y2;
                                double seg_max = (y1 > y2) ? y1 : y2;
                                if (seg_max >= y_low && seg_min <= y_high) {
                                    is_point = 1;
                                }
                            }
                            else if (ok1) {
                                if (y1 >= y_low && y1 <= y_high) {
                                    is_point = 1;
                                }
                            }

                            if (is_x_axis && is_y_axis) {
                                printf("+");
                            }
                            else if (is_x_axis) {
                                printf("-");
                            }
                            else if (is_y_axis) {
                                printf("|");
                            }
                            else if (is_point) {
                                printf("*");
                            }
                            else {
                                printf(" ");
                            }
                        }
                        printf("\n");
                    }
                    printf("Ось Y: от %.2lf до %.2lf\n", y_min, y_max);
                }
                // пункт 6: расчёт по набору аргументов
                else if (choice_2 == 6) {
                    int func_choice; // выбранная функция
                    int mode; // режим расчёта
                    int n; // число точек
                    double cur_x; // текущий аргумент

                    printf("   Какую функцию считать? (1 - F1, 2 - F2): ");
                    ok_in = scanf("%d", &func_choice);
                    if (ok_in != 1) {
                        while (getchar() != '\n');
                        printf("   Ошибка ввода выбора функции.\n");
                        continue;
                    }
                    if (func_choice != 1 && func_choice != 2) {
                        printf("   Выберите 1 или 2.\n");
                        continue;
                    }

                    if (func_choice == 1) {
                        fn = F1;
                    }
                    else {
                        fn = F2;
                    }

                    printf("   Выберите режим:\n");
                    printf("   1. Свой набор аргументов\n");
                    printf("   2. 10 значений по начальному x и шагу\n");
                    printf("   3. Случайные точки на заданном промежутке\n");
                    printf("   Ваш выбор: ");
                    ok_in = scanf("%d", &mode);
                    if (ok_in != 1) {
                        while (getchar() != '\n');
                        printf("   Ошибка ввода режима.\n");
                        continue;
                    }

                    if (mode == 1) {
                        printf("   Сколько чисел хотите ввести? ");
                        ok_in = scanf("%d", &n);
                        if (ok_in != 1) {
                            while (getchar() != '\n');
                            printf("   Ошибка ввода количества.\n");
                            continue;
                        }
                        if (n <= 0) {
                            printf("   Количество должно быть больше нуля.\n");
                            continue;
                        }

                        puts("-------------------");
                        puts("|    x    |  F(x) |");
                        puts("-------------------");
                        for (int i = 0; i < n; i++) {
                            printf("   Введите x (%d): ", i + 1);
                            ok_in = scanf("%lf", &cur_x);
                            if (ok_in != 1) {
                                while (getchar() != '\n');
                                printf("   Ошибка ввода x (%d), повторите ввод.\n", i + 1);
                                i--;
                                continue;
                            }
                            if (func_choice == 1 && cur_x == 0.0) {
                                printf("| %7.2lf | ОДЗ!  |\n", cur_x);
                            }
                            else {
                                res = fn(cur_x);
                                printf("| %7.2lf | %5.2lf |\n", cur_x, res);
                            }
                        }
                        puts("-------------------");
                    }
                    else if (mode == 2) {
                        double x0, step; // начальный x и шаг
                        printf("   Введите начальный x и шаг: ");
                        ok_in = scanf("%lf %lf", &x0, &step);
                        if (ok_in != 2) {
                            while (getchar() != '\n');
                            printf("   Ошибка ввода начального x и шага.\n");
                            continue;
                        }

                        puts("-------------------");
                        puts("|    x    |  F(x) |");
                        puts("-------------------");
                        for (int i = 0; i < 10; i++) {
                            cur_x = x0 + i * step;
                            if (func_choice == 1 && cur_x == 0.0) {
                                printf("| %7.2lf | ОДЗ!  |\n", cur_x);
                            }
                            else {
                                res = fn(cur_x);
                                printf("| %7.2lf | %5.2lf |\n", cur_x, res);
                            }
                        }
                        puts("-------------------");
                    }
                    else if (mode == 3) {
                        int seed; // начальное число для генератора
                        printf("   Введите границы промежутка: ");
                        ok_in = scanf("%lf %lf", &xn, &xk);
                        if (ok_in != 2) {
                            while (getchar() != '\n');
                            printf("   Ошибка ввода границ промежутка.\n");
                            continue;
                        }
                        if (xn >= xk) {
                            printf("   Начало промежутка должно быть меньше конца.\n");
                            continue;
                        }
                        printf("   Введите начальное число для генератора: ");
                        ok_in = scanf("%d", &seed);
                        if (ok_in != 1) {
                            while (getchar() != '\n');
                            printf("   Ошибка ввода числа.\n");
                            continue;
                        }
                        printf("   Сколько точек взять? ");
                        ok_in = scanf("%d", &n);
                        if (ok_in != 1) {
                            while (getchar() != '\n');
                            printf("   Ошибка ввода количества точек.\n");
                            continue;
                        }
                        if (n <= 0) {
                            printf("   Количество должно быть больше нуля.\n");
                            continue;
                        }

                        srand((unsigned int)seed);

                        puts("-------------------");
                        puts("|    x    |  F(x) |");
                        puts("-------------------");
                        for (int i = 0; i < n; i++) {
                            cur_x = xn + ((double)rand() / (double)RAND_MAX) * (xk - xn);
                            if (func_choice == 1 && cur_x == 0.0) {
                                printf("| %7.2lf | ОДЗ!  |\n", cur_x);
                            }
                            else {
                                res = fn(cur_x);
                                printf("| %7.2lf | %5.2lf |\n", cur_x, res);
                            }
                        }
                        puts("-------------------");
                    }
                    else {
                        printf("   Выберите режим от 1 до 3.\n");
                    }
                }
                else if (choice_2 != 7) {
                    printf("   Выберите пункт от 1 до 7.\n");
                }

            } while (choice_2 != 7);
        }
        // пункт 2: индивидуальное задание с массивом в динамической памяти
        else if (choice_1 == 2) {
            int n; // размер массива

            printf("   Введите размер массива (от 1 до 100) (все значния в массиве вводятся с клавитуры): ");
            ok_in = scanf("%d", &n);
            if (ok_in != 1) {
                while (getchar() != '\n');
                printf("   Ошибка ввода размера массива.\n");
                continue;
            }
            if (n < 1 || n > 100) {
                printf("   Размер массива должен быть от 1 до 100.\n");
                continue;
            }

            // выделяем память в куче под n элементов типа double
            double* arr = (double*)malloc((size_t)n * sizeof(double));
            if (arr == NULL) {
                printf("   Ошибка выделения памяти.\n");
                continue;
            }

            int bad_input = 0;
            for (int i = 0; i < n; i++) {
                printf("   Элемент [%d]: ", i);
                ok_in = scanf("%lf", &arr[i]);
                if (ok_in != 1) {
                    while (getchar() != '\n');
                    printf("   Ошибка ввода элемента [%d].\n", i);
                    bad_input = 1;
                    break;
                }
            }
            if (bad_input) {
                // освобождаем память даже при ошибке ввода элементов
                free(arr);
                arr = NULL;
                continue;
            }

            group_mas(arr, n);

            printf("   Массив после перестановки:\n   ");
            for (int i = 0; i < n; i++) {
                printf("%.2lf ", arr[i]);
            }
            printf("\n");

            // освобождаем выделенную память после обработки массива
            free(arr);
            arr = NULL;
        }
        else if (choice_1 != 3) {
            printf("   Введите число от 1 до 3.\n");
        }

    } while (choice_1 != 3);

    printf("   До свидания!\n");
    return 0;
}

// переставляет элементы: сначала < 0, потом == 0, потом > 0
void group_mas(double arr[], int n) {
    double* tmp = (double*)malloc((size_t)n * sizeof(double)); // временный динамический массив
    if (tmp == NULL) {
        return;
    }
    int k = 0; // индекс во временном массиве

    // отрицательные
    for (int i = 0; i < n; i++) {
        if (arr[i] < 0.0) {
            tmp[k] = arr[i];
            k++;
        }
    }

    // нулевые
    for (int i = 0; i < n; i++) {
        if (arr[i] == 0.0) {
            tmp[k] = arr[i];
            k++;
        }
    }

    // положительные
    for (int i = 0; i < n; i++) {
        if (arr[i] > 0.0) {
            tmp[k] = arr[i];
            k++;
        }
    }

    // возвращаем обратно в arr
    for (int i = 0; i < n; i++) {
        arr[i] = tmp[i];
    }

    free(tmp);
    tmp = NULL;
}

// подготовка значений графика (одномерный массив по столбцам)
void prep_graph(double xn, double xk, double (*fn)(double), int func_choice,
                double vals[60]) {
    int width = 60; // ширина поля

    for (int j = 0; j < width; j++) {
        double current_x = xn + (xk - xn) * j / (width - 1); // X текущего столбца
        if (func_choice == 1 && current_x == 0.0) {
            vals[j] = NAN;
            continue;
        }
        vals[j] = fn(current_x); // значение функции в столбце
    }
}

// первая функция: F1(x) = sin(pi * x) / x - 2 * cos(2 * pi * x)
double F1(double x) {
    return sin(M_PI * x) / x - 2.0 * cos(2.0 * M_PI * x);
}

// вторая функция
double F2(double x) {
    double u; // промежуточная переменная
    if (x < 1.0) {
        u = x * x - 2.0 * x;
    }
    else {
        u = sqrt(x + 3.0);
    }
    return log(1.0 + u * u) + cos(u);
}
