#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

/**
 * @brief считывание вещественного числа с проверкой ввода
 * @param message текст подсказки для пользователя
 * @return считанное значение типа double
 */
double getValue(const char* message);

/**
 * @brief проверка корректности шага табулирования
 * @param step шаг изменения аргумента
 */
void checkStep(const double step);

/**
 * @brief проверка корректности границ интервала
 * @param xbegin начало интервала
 * @param xend конец интервала
 */
void checkSegment(const double xbegin, const double xend);

/**
 * @brief проверка корректности заданной точности
 * @param e погрешность вычисления ряда
 */
void checkEpsilon(const double e);

/**
 * @brief проверка попадания аргумента в область сходимости ряда
 * @param x значение аргумента
 */
void checkConvergence(const double x);

/**
 * @brief вычисление точного значения заданной функции
 * @param x значение аргумента
 * @return вычисленное значение функции
 */
double getFunction(const double x);

/**
 * @brief вычисление рекуррентного множителя для перехода к следующему члену ряда
 * @param x значение аргумента
 * @param n текущий номер члена ряда
 * @return коэффициент перехода к следующему члену ряда
 */
double getCoef(const double x, const int n);

/**
 * @brief вычисление суммы функционального ряда в точке с заданной точностью
 * @param x значение аргумента
 * @param e заданная точность
 * @return сумма членов ряда
 */
double getSeriesSum(const double x, const double e);

/**
 * @brief главная функция программы
 * @return 0 при успешном завершении
 */
int main()
{
    double xbegin = getValue("Enter segment start: ");
    double xend = getValue("Enter segment end: ");
    double step = getValue("Enter step: ");
    checkStep(step);
    checkSegment(xbegin, xend);

    double e = getValue("Enter epsilon: ");
    checkEpsilon(e);

    checkConvergence(xbegin);
    checkConvergence(xend);

    printf("\n%10s | %15s | %15s\n", "x", "f(x)", "S(x)");
    printf("----------------------------------------------\n");

    int count = (int)floor((xend - xbegin) / step + 1e-9);
    for (int i = 0; i <= count; i++)
    {
        double x = xbegin + i * step;
        double f = getFunction(x);
        double s = getSeriesSum(x, e);
        printf("%10.4lf | %15.8lf | %15.8lf\n", x, f, s);
    }

    return 0;
}

double getValue(const char* message)
{
    if (message != NULL)
    {
        printf("%s\n", message);
    }
    double value = 0;
    if (scanf("%lf", &value) != 1)
    {
        printf("Input error\n");
        exit(1);
    }
    return value;
}

void checkStep(const double step)
{
    if (step <= 0)
    {
        printf("Error, step has to be positive\n");
        exit(1);
    }
}

void checkSegment(const double xbegin, const double xend)
{
    if (xbegin > xend)
    {
        printf("Error, segment begin has to be less or equal segment end\n");
        exit(1);
    }
}

void checkEpsilon(const double e)
{
    if (e <= 0)
    {
        printf("Error, epsilon has to be positive\n");
        exit(1);
    }
}

void checkConvergence(const double x)
{
    if (fabs(1.0 + x) >= 1.0 - DBL_EPSILON)
    {
        printf("Error, series diverges at x = %lf\n", x);
        exit(1);
    }
}

double getFunction(const double x)
{
    return log(1.0 / (2.0 + 2.0 * x + x * x));
}

double getCoef(const double x, const int n)
{
    double t = 1.0 + x;
    return -((double)n / (n + 1)) * t * t;
}

double getSeriesSum(const double x, const double e)
{
    double t = 1.0 + x;
    double a = -t * t;
    double sum = 0.0;
    int n = 1;

    while (fabs(a) >= e - DBL_EPSILON)
    {
        sum += a;
        a *= getCoef(x, n);
        n++;
    }
    return sum;
}
