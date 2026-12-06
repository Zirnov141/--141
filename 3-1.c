#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/**
 * @brief считывание вещественного числа с проверкой ввода
 * @param текст подсказки для пользователя
 * @return считанное значение типа double
 */
double getValue(const char* message);

/**
 * @brief проверка корректности шага табулирования
 * @param шаг изменения аргумента
 */
void checkStep(const double step);

/**
 * @brief проверка корректности границ отрезка
 * @param xbegin начало отрезка
 * @param xend конец отрезка
 */
void checkSegment(const double xbegin, const double xend);

/**
 * @brief вычисление количества шагов табулирования
 * @param xbegin начало отрезка
 * @param xend конец отрезка
 * @param шаг изменения аргумента
 * @return число шагов которые целиком помещаются на отрезке
 */
int getStepsCount(const double xbegin, const double xend, const double step);

/**
 * @brief вычисление значения заданной функции в точке x
 * @param x значение аргумента
 * @return вычисленное значение функции
 */
double getY(const double x);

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

    int stepsCount = getStepsCount(xbegin, xend, step);
    for (int i = 0; i <= stepsCount; i++)
    {
        double x = fmin(xbegin + i * step, xend);
        printf("x = %lf, y = %lf\n", x, getY(x));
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
        printf("Input error");
        exit(1);
    }
    return value;
}

void checkStep(const double step)
{
    if (step <= 0)
    {
        printf("Error, step have to be positive");
        exit(1);
    }
}

void checkSegment(const double xbegin, const double xend)
{
    if (xbegin > xend)
    {
        printf("Error, segment begin have to be less or equal segment end");
        exit(1);
    }
}

int getStepsCount(const double xbegin, const double xend, const double step)
{
    const double eps = 1e-9;
    return (int)floor((xend - xbegin) / step + eps);
}

double getY(const double x)
{
    return 3.0 * x - 14.0 + exp(x) - exp(-x);
}
