#include <stdio.h>
#include <stdlib.h>
#include "minunit.h"

// __________________________________________________________________________________________________________________________________________________________________________________________

// Задание 1 (творческое). exchange
// Напишите функцию exchange(void *i, void *j, size_t size), которая меняет значения двух ячеек местами.
// Местами должны поменяться `size` байт.
// Напишите как можно больше тестов для этой функции (не меньше 5)
// При желании: используйте фреймворк наподобие MinUnit https://github.com/siu/minunit

void exchange(void *i, void *j, size_t size)
{
    // приводим void* к указателю на переменную размером в 1 байт (т.е. адрес остается тем же, меняются правила чтения переменной)
    unsigned char *ptr1 = (unsigned char *)i;
    unsigned char *ptr2 = (unsigned char *)j;

    // меняем местами каждый байт
    for (size_t k = 0; k < size; k++)
    {
        unsigned char temp = ptr1[k];
        ptr1[k] = ptr2[k];
        ptr2[k] = temp;
    }
}

// 1. обмен целых чисел
MU_TEST(test_exchange_int)
{
    int a = 42, b = -100;
    exchange(&a, &b, sizeof(int));
    mu_assert_int_eq(-100, a);
    mu_assert_int_eq(42, b);
}

// 2. обмен вещественных чисел
MU_TEST(test_exchange_double)
{
    double d1 = 3.1415, d2 = 2.7182;
    exchange(&d1, &d2, sizeof(double));
    mu_assert_double_eq(2.7182, d1);
    mu_assert_double_eq(3.1415, d2);
}

// 3. обмен строк целиком
MU_TEST(test_exchange_strings)
{
    char s1[10] = "Hello";
    char s2[10] = "World";
    exchange(s1, s2, sizeof(s1));
    mu_assert_string_eq("World", s1);
    mu_assert_string_eq("Hello", s2);
}

// 4. частичный обмен байтов (первые 2 элемента массива)
MU_TEST(test_exchange_partial_array)
{
    int arr1[4] = {1, 2, 3, 4};
    int arr2[4] = {10, 20, 30, 40};
    exchange(arr1, arr2, 2 * sizeof(int));

    mu_assert_int_eq(10, arr1[0]);
    mu_assert_int_eq(20, arr1[1]);
    mu_assert_int_eq(3, arr1[2]); // не должно поменяться, т.к. в `exchange` передаем size, равный 2-м интам

    mu_assert_int_eq(1, arr2[0]);
    mu_assert_int_eq(2, arr2[1]);
    mu_assert_int_eq(30, arr2[2]); // аналогично с комментарием выше
}

// 5. граничные случаи (size == 0 и обмен переменной самой с собой)
MU_TEST(test_exchange_edge_cases)
{
    int x = 10, y = 20;
    exchange(&x, &y, 0);
    mu_assert_int_eq(10, x);
    mu_assert_int_eq(20, y);

    exchange(&x, &x, sizeof(int));
    mu_assert_int_eq(10, x);
}

MU_TEST_SUITE(exchange_suite)
{
    MU_RUN_TEST(test_exchange_int);
    MU_RUN_TEST(test_exchange_double);
    MU_RUN_TEST(test_exchange_strings);
    MU_RUN_TEST(test_exchange_partial_array);
    MU_RUN_TEST(test_exchange_edge_cases);
}

// __________________________________________________________________________________________________________________________________________________________________________________________

// Задание 2. Указатели на массивы в качестве аргументов.
// Напишите функцию поиска минимального элемента в динамическом двухмерном массиве целых чисел

// 1. если выделен сплошняковый кусок памяти {{v1, v2, v3}, {v4, v5, ...}, ...}
int find_min_num1(int *arr, int size1, int size2)
{
    int min = arr[0];
    for (int i = 0; i < size1; i++)
    {
        for (int j = 0; j < size2; j++)
        {
            if (*(arr + i * size2 + j) < min)
            {
                min = *(arr + i * size2 + j);
            }
        }
    }
    return min;
}

// 2. если массив создавался как указатели на другие массивы {ptr1, ptr2, ptr3, ...}
int find_min_num2(int **arr, int size1, int size2)
{
    int min = **arr;
    for (int i = 0; i < size1; i++)
    {
        for (int j = 0; j < size2; j++)
        {
            if (*(*(arr + i) + j) < min)
            {
                min = *(*(arr + i) + j);
            }
        }
    }
    return min;
}

// __________________________________________________________________________________________________________________________________________________________________________________________

// Задание 3. Напишите функцию сравнения двух строк - `myStrCmp`:
// Функция должна принимать два указателя на сравниваемые
// строки (возможно, понадобится сказать компилятору, что функция
// не имеет права модифицировать содержимое строк)
// Функция должна возвращать отрицательное значение, если
// первая строка лексиграфически меньше второй, 0 - если они равны
// и положительное значение, если первая строка больше второй.
// Вспомните, что признаком конца строки является нулевой байт.
// Пользоваться функцией `strcmp` из библиотеки нельзя

int myStrCmp(const char *str1, const char *str2)
{
    int i = 0;
    while ((str1[i] != '\0') && (str2[i] != '\0'))
    {
        if (str1[i] < str2[i])
        {
            return -1;
        }
        else if (str1[i] > str2[i])
        {
            return 1;
        }
        i++;
    }

    // если одна строка является началом другой, например строки "car" and "cartography"
    if ((str1[i] == '\0') && (str2[i] == '\0'))
    {
        return 0;
    }
    else if ((str1[i] == '\0') && (str2[i] != '\0'))
    {
        return -1;
    }
    else
    {
        return 1;
    }
}

// __________________________________________________________________________________________________________________________________________________________________________________________

// Задание 4. Создайте одномерный динамический массив, заполните его значениями.
// Напишите функцию, которая добавляет в массив новое значение только при условии,
// что такого значения в массиве еще нет. Подсказка: при этом размер
// массива должен увеличиться!
// Для проверки напишите функцию, которая выводит значения всех элементов на экран
int *add_new_element(int *arr, int size, int num)
{
    // проверим, есть ли элемент в массиве
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == num)
        {
            return arr;
        }
    }

    int *new_arr = malloc((size + 1) * sizeof(int));
    for (int i = 0; i < size; i++)
    {
        new_arr[i] = arr[i];
    }

    new_arr[size] = num;

    return new_arr;
}

void print_array(int *arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
}

// __________________________________________________________________________________________________________________________________________________________________________________________

// Задание 5. Рекурсивные функции.
// 5a. Напишите рекурсивную функцию вычисления суммы первых N натуральных чисел
int triangle_num(int num)
{
    if (num <= 1)
    {
        return num;
    }
    return num + triangle_num(num - 1);
}
// 5б. Напишите рекурсивную функцию для вычисления N-го числа Фибоначчи
int fibonacci_num(int n)
{
    if (n <= 0)
    {
        return 0;
    }

    if (n == 1 || n == 2)
    {
        return 1;
    }

    return fibonacci_num(n - 1) + fibonacci_num(n - 2);
}

// __________________________________________________________________________________________________________________________________________________________________________________________

// Задание 6. Возвращение адреса.
// Напишите функцию, которая находит минимальное значение в массиве,
// таким образом, чтобы ее вызов можно было использовать слева от знака
// равенства: *myMin(параметры) = 0;
// подсказка: функция должна возвращать указатель

int *myMin(int *arr, int size)
{
    int *result = arr;
    int min_num = *arr;

    for (int i = 1; i < size; i++)
    {
        if (arr[i] < min_num)
        {
            min_num = arr[i];
            result = &arr[i];
        }
    }

    return result;
}

int main()
{
    // 1
    MU_RUN_SUITE(exchange_suite);
    MU_REPORT();

    // раскомментировать для прогона тестов minunit
    // return MU_EXIT_CODE;

    // 2.1
    int n2 = 2, m2 = 3; // [[x, x, x], [x, x, x]]
    int (*arr2)[m2] = malloc(n2 * sizeof(*arr2));

    for (int i = 0; i < n2; i++)
    {
        for (int j = 0; j < m2; j++)
        {
            arr2[i][j] = i + j;
        }
    }
    printf("%d", find_min_num1(&arr2[0][0], n2, m2));

    // 2.2
    // аналогично [[x, x, x], [x, x, x]]
    int **arr22 = malloc(n2 * sizeof(*arr22));

    for (int i = 0; i < n2; i++)
    {
        arr22[i] = malloc(m2 * sizeof(*arr22[i]));

        for (int j = 0; j < m2; j++)
        {
            arr22[i][j] = i + j;
        }
    }
    printf("%d", find_min_num2(arr22, n2, m2));

    // 3
    char str1[] = "abc";
    char str2[] = "cde";
    printf("%d", myStrCmp(str1, str2));

    // 4
    printf("\n\n\ntask 4\n");

    int n4 = 5;
    int *arr4 = malloc(n4 * sizeof(int));
    for (int i = 0; i < n4; i++)
    {
        arr4[i] = i;
    }

    printf("default arr: ");
    print_array(arr4, n4);
    printf("\n");

    printf("lets add 2 in arr\nnew arr: ");
    arr4 = add_new_element(arr4, n4, 2);
    print_array(arr4, n4);
    printf("\n");

    printf("lets add 777 in arr\nnew arr: ");
    int *new_arr = add_new_element(arr4, n4, 777);

    // предотвращение утечки памяти
    if (new_arr != arr4)
    {
        free(arr4);
        arr4 = new_arr;
        n4++;
    }

    printf("\n");

    // 5a
    printf("\n\n\ntask 5\n");
    int t_num = triangle_num(5);
    printf("traingle num: %d\n", t_num);

    // 5b
    int f_num = fibonacci_num(2);
    printf("fibonacci num: %d\n", f_num);

    // 6
    int n6 = 5;
    int arr6[5] = {1, 2, 3, 4, 5};
    *myMin(arr6, n6) = 0;

    // освобождение памяти
    free(arr2);
    for (int i = 0; i < n2; i++)
    {
        free(arr22[i]);
    }
    free(arr22);
    free(arr4);

    return 0;
}
