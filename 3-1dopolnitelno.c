#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

/**
 * @brief считывание вещественного числа с проверкой ввода
 * @param message текст подсказки для пользователя
 * @return считанное значение типа double
 */
double getValue(const char* message);

/**
 * @brief проверка корректности порогового значения h
 * @param h предельное значение суммы, должно быть натуральным числом
 */
void checkLimit(const double h);

/**
 * @brief главная функция программы
 * @return 0 при успешном завершении
 */
int main()
{
    double h = getValue("Enter h: ");
    checkLimit(h);
    int n = 0;
    long long s = 0;
    while (s < h)
    {
        n++;
        s += n;
    }
    printf("Last term = %d, Sum = %lld\n", n, s);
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

void checkLimit(const double h)
{
    if (h <= 0 || h != floor(h))
    {
        printf("Error, h has to be a natural number");
        exit(1);
    }
    if (h > INT_MAX)
    {
        printf("Error, h is too big");
        exit(1);
    }
}
