

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <getopt.h>

/* Точность вычислений */
#define EPS1 1e-7
#define EPS2 1e-6
/* Глобальные переменные для хранения числа итераций при поиске корней */
static int iter1 = 0;
static int iter2 = 0;
static int iter3 = 0;
static int iter4 = 0;
static int iter5 = 0;
/* ---------------------- Вспомогательная функция, возвращающая 0 ---------------------- */
double zero(double x) {
    (void)x;
    return 0.0;
}

/* ---------------------- Определения кривых ---------------------- */
double f1(double x) {
    return 0.6 * x + 3.0;
}

double F1(double x){
    return 0.3*x*x +3*x +7.5;
}

double f2(double x) {
    double t = x - 2.0;
    return t * t * t - 1.0;
}

double F2(double x){
    return (x*x*x*x)*0.25 - x*x*x*2 + 6*x*x - 9*x + 6.75;
}

double f3(double x) {
    return 3.0 / x;
}

double F3(double x){
    if(x<0) x=x*(-1);
    return log(x) + 1;
}
/* ---------------------- Функция поиска корня (метод бисекции) ---------------------- */
double root(double (*f)(double), double (*g)(double),
            double a, double b, double eps, int *iter) {
    double fa = f(a) - g(a);
    double fb = f(b) - g(b);
    int cnt = 0;

    if (fa * fb > 0) {
        fprintf(stderr, "Ошибка: на отрезке [a=%g, b=%g] нет смены знака.\n", a, b);
        fprintf(stderr, "Ошибка:  fa=%g, fb=%g нет смены знака.\n", fa, fb);
        exit(EXIT_FAILURE);
    }
   
    while(fabs(b-a)>(2*eps)) {
        double c = (a + b) / 2.0;
        double fc = f(c) - g(c);
        cnt++;

        if (fc == 0.0) {
            a = b = c;
            break;
        }
        if (fa * fc < 0) {
            b = c;
            fb = fc;
        } else {
            a = c;
            fa = fc;
        }
    }
    if (iter) *iter = cnt;
    return (a + b) / 2.0;
}

/* ---------------------- Функция численного интегрирования (адаптивный метод Симпсона) ---------------------- */
double simpson(double (*f)(double), double a, double b) {
    double m = (a + b) / 2.0;
    return (b - a) / 6.0 * (f(a) + 4.0 * f(m) + f(b));
}

double integral(double (*f)(double), double a, double b, double eps) {
    double m = (a + b) / 2.0;
    double S = simpson(f, a, b);
    double S_left = simpson(f, a, m);
    double S_right = simpson(f, m, b);
    double S2 = S_left + S_right;

    if (fabs(S2 - S) < 15.0 * eps) {
        return S2 + (S2 - S) / 15.0;
    } else {
        return integral(f, a, m, eps / 2.0) + integral(f, m, b, eps / 2.0);
    }
}


/* ---------------------- Тестирование функций ---------------------- */
void test_root() {
    printf("--- Тестирование root() ---\n");
    int iter;
    double eps = 1e-8;

    // Тест 1: x^2 - 2 = 0 на [1,2] -> корень sqrt(2) ≈ 1.41421356
    double square_minus_2(double x) { return x*x - 2.0; }
    double r1 = root(square_minus_2, zero, 1.0, 2.0, eps, &iter);
    printf("x^2-2=0, x=%.10f, итераций %d (ожидается 1.4142135624)\n", r1, iter);

    // Тест 2: sin(x) = 0 на [3,4] -> корень π ≈ 3.14159265
    double r2 = root(sin, zero, 3.0, 4.0, eps, &iter);
    printf("sin(x)=0, x=%.10f, итераций %d (ожидается 3.1415926536)\n", r2, iter);

    // Тест 3: x^3 - x - 2 = 0 на [1,2] -> корень ≈ 1.52137971
    double cube(double x) { return x*x*x - x - 2.0; }
    double r3 = root(cube, zero, 1.0, 2.0, eps, &iter);
    printf("x^3-x-2=0, x=%.10f, итераций %d\n", r3, iter);
}

void test_integral() {
    printf("--- Тестирование integral() ---\n");
    double eps = 1e-6;

    // Тест 1: ∫ sin(x) dx от 0 до π = 2
    double i1 = integral(sin, 0.0, M_PI, eps);
    printf("∫ sin(x) dx [0,π] = %.10f (ожидается 2.0)\n", i1);

    // Тест 2: ∫ 1 dx от 0 до 1 = 1
    double one(double x) { (void)x; return 1.0; }
    double i2 = integral(one, 0.0, 1.0, eps);
    printf("∫ 1 dx [0,1] = %.10f (ожидается 1.0)\n", i2);

    // Тест 3: ∫ x^2 dx от 0 до 1 = 1/3
    double sq(double x) { return x*x; }
    double i3 = integral(sq, 0.0, 1.0, eps);
    printf("∫ x^2 dx [0,1] = %.10f (ожидается 0.3333333333)\n", i3);
}

/* ---------------------- Основная программа ---------------------- */
int main(int argc, char **argv) {
    int print_x = 0;
    int print_iter = 0;
    int test_mode = 0;
    int help_mode = 0;

    static struct option long_options[] = {
        {"help",      no_argument, 0, 'h'},
        {"print-x",   no_argument, 0, 'x'},
        {"print-iter",no_argument, 0, 'i'},
        {"test",      no_argument, 0, 't'},
        {0, 0, 0, 0}
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "hxit", long_options, NULL)) != -1) {
        switch (opt) {
            case 'h': help_mode = 1; break;
            case 'x': print_x = 1; break;
            case 'i': print_iter = 1; break;
            case 't': test_mode = 1; break;
            default:
                fprintf(stderr, "Используйте -h для справки.\n");
                exit(EXIT_FAILURE);
        }
    }

    if (help_mode) {
        printf("Программа вычисляет площадь фигуры, образованной кривыми:\n");
        printf("  f1(x) = 0.6*x + 3\n");
        printf("  f2(x) = (x-2)^3 - 1\n");
        printf("  f3(x) = 3/x\n\n");
        printf("Ключи командной строки:\n");
        printf("  -h, --help        показать эту справку\n");
        printf("  -x, --print-x     вывести абсциссы точек пересечения\n");
        printf("  -i, --print-iter  вывести число итераций для каждого корня\n");
        printf("  -t, --test        выполнить тестирование функций root() и integral()\n");
        return 0;
    }

    if (test_mode) {
        test_root();
        printf("\n");
        test_integral();
        return 0;
    }

    double x_f1_f3_d = root(f1, f3, 0.5, 1.0, EPS1, &iter1);
    double x_f2_f3_e = root(f2, f3, 3.0, 3.5, EPS1, &iter2);
    double x_f1_f2_a = root(f1, f2, 3.5, 4.0, EPS1, &iter3);
    double x_f1_f3_c = root(f1, f3, -5.5, -6.0, EPS1, &iter4);
    double x_f2_f3_b = root(f2, f3, -0.1, -0.6, EPS1, &iter5);


        if(print_x){printf("Точки пересечения (с точностью %g):\n", EPS1);
        printf("  f1 и f3: x = %.10f\n", x_f1_f3_d);
        printf("  f2 и f3: x = %.10f\n", x_f2_f3_e);
        printf("  f1 и f2: x = %.10f\n", x_f1_f2_a);
        printf("  f1 и f3: x_c = %.10f\n", x_f1_f3_c);
        printf("  f2 и f3: x_b = %.10f\n", x_f2_f3_b);}
    

        if(print_iter){printf("=================================\n");
        printf("Число итераций:\n");
        printf("  для f1-f3: %d\n", iter1);
        printf("  для f2-f3: %d\n", iter2);
        printf("  для f1-f2: %d\n", iter3);
        printf("  для f1-f3_c: %d\n", iter4);
        printf("  для f2-f3_b: %d\n", iter5);}
    
    double S1 = fabs(integral(f1, x_f1_f3_c, x_f2_f3_b, EPS2));//(C;B)
    double S2 = fabs(integral(f2, x_f2_f3_b, 3.0, EPS2)); //(B;3)
    double S3 = fabs(integral(f1, -5.0, x_f1_f3_d, EPS2)); //(-5;D)
    double S4 = fabs(integral(f3, x_f1_f3_d, x_f2_f3_e, EPS2)); //(D;E)
    double S5 = fabs(integral(f1, x_f1_f3_d, x_f1_f2_a, EPS2)); //(D;A)
    double S6 = fabs(integral(f2, 3.0, x_f1_f2_a, EPS2)); //(3; A)
    double S7 = fabs(integral(f2, 3.0, x_f2_f3_e, EPS2)); //(3; E)
    double S8 = fabs(integral(f1, x_f1_f3_c, -5.0, EPS2)); //(3; E)
    double S_DAE = S5 - (S4+S6); //(D; A; E)
    double S_CDEB = (S1 + S2 + S3 + S4) - (S7 + S8); //(C;D;E;B)
    
    printf("=================================\n");
    printf("Площадь фигуры s1= %.10f\n", S1);
    printf("Площадь фигуры s2= %.10f\n", S2);
    printf("Площадь фигуры s3= %.10f\n", S3);
    printf("Площадь фигуры s4= %.10f\n", S4);
    printf("Площадь фигуры s5= %.10f\n", S5);
    printf("Площадь фигуры s6= %.10f\n", S6);
    printf("Площадь фигуры s7= %.10f\n", S7);
    printf("Площадь фигуры s8= %.10f\n", S8);

    printf("=================================\n");    
    printf("Площадь фигуры S_DAE= %.10f\n", S_DAE);
    printf("Площадь фигуры S_CDEB= %.10f\n", S_CDEB);
    
    //printf("Площадь фигуры primitive= %.10f\n", result);
    return 0;
}
