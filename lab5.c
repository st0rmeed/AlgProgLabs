#include <math.h>
#include "book.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// 1
double sum(double a, double b) { return a + b; }
double sub(double a, double b) { return a - b; }
double mul(double a, double b) { return a * b; }
double division(double a, double b) { return a / b; } // статический анализатор жалуется на название `div`
double degree(double a, double b) { return pow(a, b); }

// __________________________________________________________________________________________________________________________________________________________________________________________

// 2, пузырьком
void sort(void *arr, int arr_length, int size_element, char (*cmp_func)(const void *, const void *))
{
    char *base = (char *)arr; // двигаемся по байтам
    void *temp = malloc(size_element);
    if (!temp)
        return;

    for (int i = 0; i < arr_length - 1; i++)
    {
        for (int j = 0; j < arr_length - i - 1; j++)
        {
            // Вычисляем адреса j-го и (j+1)-го элементов
            void *elem1 = base + j * size_element;
            void *elem2 = base + (j + 1) * size_element;

            // Если первый элемент больше второго (> 0), меняем их местами
            if (cmp_func(elem1, elem2) > 0)
            {
                memcpy(temp, elem1, size_element);
                memcpy(elem1, elem2, size_element);
                memcpy(elem2, temp, size_element);
            }
        }
    }

    free(temp);
}

// 2а
char cmpInt(const void *a, const void *b)
{
    int num1 = *(const int *)a;
    int num2 = *(const int *)b;
    if (num1 < num2)
        return -1;
    if (num1 > num2)
        return 1;
    return 0;
}

// 2б
char cmpDouble(const void *a, const void *b)
{
    double num1 = *(const double *)a;
    double num2 = *(const double *)b;
    if (num1 < num2)
        return -1;
    if (num1 > num2)
        return 1;
    return 0;
}

// 2в
char cmpStr(const void *a, const void *b)
{
    // Элемент массива — это char*, значит указатель на элемент — const char**
    const char *str1 = *(const char **)a;
    const char *str2 = *(const char **)b;
    int res = strcmp(str1, str2);
    if (res < 0)
        return -1;
    if (res > 0)
        return 1;
    return 0;
}

// __________________________________________________________________________________________________________________________________________________________________________________________

// 3
int calcNumber(int a) { return a * 10; }
int calcAnotherNumber(int a) { return a * 100; }
int calcOtherNumber(int a) { return a * 1000; }

// __________________________________________________________________________________________________________________________________________________________________________________________

// 4

void print_struct(Book *book)
{
    printf("author: %s\n  title: %s\n  price: %d\n  year: %d\n  type: %s\n\n\n", book->author, book->title, book->price, book->year, book->type);
}

int main()
{
    // --- Задание 1. Указатель на функцию. "Калькулятор" ---
    // Напишите функции:
    // 1) sum - принимает два значения типа double и возвращает сумму
    // 2) sub - разность
    // 3) mul - произведение
    // 4) div - результат деления
    // 5) возведение в степень - можно воспользоваться pow() из <math.h>

    // Сделайте интерфейс калькулятора.
    // Пока пользователь хочет пользоваться калькулятором (пока не введёт символ 'x'),
    // он может вводить два значения (два числа) и знак операции;
    // результат выводится на экран.
    // Также пользователь может вводить в качестве одного из значений ANS,
    // что соответствует последнему результату вычислений.
    // Если ввод некорректный, нужно сообщить об этом пользователю и продолжить работу

    /* Пример:
        (пользователь) 1 + 4
        (вывод) 5-
        (пользователь) 3 * ANS
        (вывод) 15
        (пользователь) 3++
        (вывод) incorrect input, please try again
        (пользователь) x
        (вывод) bye bye
    */

    double num1, num2, result = 0;
    char operation; // `temp_num1/2` используется для проверки на `ANS`
    char text[100], temp_num2[100], temp_num1[100];

    scanf(" %99[^\n]", text);

    while (!(text[0] == 'x' && text[1] == '\0'))
    {
        if (sscanf(text, "%99s %c %99s", temp_num1, &operation, temp_num2) != 3)
        {
            printf("incorrect input, please try again\n");
            scanf(" %99[^\n]", text);
            continue;
        }

        // первое число
        if (temp_num1[0] == 'A' && temp_num1[1] == 'N' && temp_num1[2] == 'S' && temp_num1[3] == '\0')
        {
            num1 = result;
        }
        else
        {
            if (sscanf(temp_num1, "%lf", &num1) != 1)
            {
                printf("incorrect input, please try again\n");
                scanf(" %99[^\n]", text);
                continue;
            }
        }

        // второе число
        if (temp_num2[0] == 'A' && temp_num2[1] == 'N' && temp_num2[2] == 'S' && temp_num2[3] == '\0')
        {
            num2 = result;
        }
        else
        {
            if (sscanf(temp_num2, "%lf", &num2) != 1)
            {
                printf("incorrect input, please try again\n");
                scanf(" %99[^\n]", text);
                continue;
            }
        }

        if (operation == '+')
        {
            result = sum(num1, num2);
            printf("result: %lf \n", result);
        }
        else if (operation == '-')
        {
            result = sub(num1, num2);
            printf("result: %lf \n", result);
        }
        else if (operation == '*')
        {
            result = mul(num1, num2);
            printf("result: %lf \n", result);
        }
        else if (operation == '/')
        {
            result = division(num1, num2);
            printf("result: %lf \n", result);
        }
        else if (operation == '^')
        {
            result = degree(num1, num2);
            printf("result: %f\n", result);
        }
        else
        {
            printf("incorrect input, please try again\n");
        }

        scanf(" %99[^\n]", text);
    }

    printf("bye bye\n\n");

    // __________________________________________________________________________________________________________________________________________________________________________________________

    // --- Задание 2. Указатель на функцию в качестве аргумента ---
    // 2а. Реализуйте функцию сортировки любых объектов sort, которая принимает следующие параметры:
    // 1) указатель на первый сортируемый элемент (void*)
    // 2) количество сортируемых элементов
    // 3) размер элемента в байтах
    // 4) указатель на функцию сравнения элементов, которая принимает также два указателя и возвращает char
    //    (отрицательный, 0 или положительный)

    // В качестве примера напишите функцию cmpInt,
    // которая принимает два void указателя и
    // возвращает тип char - результат сравнения:
    // <0 - первый элемент меньше, чем второй
    // =0 - равны
    // >0 - первый элемент больше, чем второй

    // Пример использования:
    /*
    {
        int a = {5, 7, 3, -1, 2, 3};
        int aLen = 6;
        sort((void*)a, aLen, sizeof(int), cmpInt);
    }
    */

    // Задание 2б. По аналогии с 8а создайте вспомогательную
    // функцию cmpDouble. Примените функцию сортировки к массиву дробных чисел

    // Задание 2в. По аналогии с 8а создайте вспомогательные
    // функцию cmpStr; вызовите написанную ранее функцию
    // для сортировки массива указателей на строки.
    //  char* arStr[] = {"QQQ", "SDF", "ABC"...};

    // __________________________________________________________________________________________________________________________________________________________________________________________

    // --- Задание 3. Массивы указателей на функцию ---
    // Напишите несколько функций вида
    // int calcNumber(int);
    // int calcAnotherNumber(int);
    // и так далее

    // Объявите и проинициализируйте массив указателей на функции.
    // Вызовите различные функции из массива

    // реализованы простенькие функции, которые умножают число на 10, 100 и 1000 соответственно
    int (*arr_func[])(int) = {calcNumber, calcAnotherNumber, calcOtherNumber};
    printf("arr_func[0]: %d\n", arr_func[0](7));
    printf("arr_func[1]: %d\n", arr_func[1](7));
    printf("arr_func[2]: %d\n\n\n", arr_func[2](7));

    // __________________________________________________________________________________________________________________________________________________________________________________________

    // --- Задание 4. Структуры ---
    // Задание 4a. Объявите структуру Book, описывающую книгу
    // (автор, заглавие, год издания, цена, категория…).
    // Подумайте, какого типа могут быть поля структуры.
    // Объявление структуры рекомендуется выносить в заголовочный файл.

    // date.h

    // Задание 4б. Создайте разными способами (статический, динамический)
    // экземпляры (объекты) типа Book
    Book static_book = {0};
    Book *ptr_dynamic_book = malloc(sizeof(Book));

    // Задание 4в. Заполните поля созданных объектов.
    // Напоминание: в строках нужна "защита" от выхода за границы массива.

    // хочется вынести в отдельный код функцию копирования, но в задании не просят этого...
    char static_book_author[] = "Пушкин";
    char static_book_type[] = "Роман";
    char static_book_title[] = "Капитанская дочка";
    for (int i = 0; i < sizeof(static_book_author) && i < sizeof(static_book.author); i++)
    {
        static_book.author[i] = static_book_author[i];
    }
    for (int i = 0; i < sizeof(static_book_title) && i < sizeof(static_book.title); i++)
    {
        static_book.title[i] = static_book_title[i];
    }
    for (int i = 0; i < sizeof(static_book_type) && i < sizeof(static_book.type); i++)
    {
        static_book.type[i] = static_book_type[i];
    }
    static_book.year = 1900;
    static_book.price = 2222;

    char dynamic_book_author[] = "Полевой";
    char dynamic_book_title[] = "Повесть о настоящем человеке";
    char dynamic_book_type[] = "Повесть";
    for (int i = 0; i < sizeof(dynamic_book_author) && i < sizeof(static_book.author); i++)
    {
        ptr_dynamic_book->author[i] = dynamic_book_author[i];
    }
    for (int i = 0; i < sizeof(dynamic_book_title) && i < sizeof(static_book.title); i++)
    {
        ptr_dynamic_book->title[i] = dynamic_book_title[i];
    }
    for (int i = 0; i < sizeof(dynamic_book_type) && i < sizeof(static_book.type); i++)
    {
        ptr_dynamic_book->type[i] = dynamic_book_type[i];
    }
    ptr_dynamic_book->year = 1990;
    ptr_dynamic_book->price = 3333;

    // Задание 4г. Напишите функцию, выводящую на экран реквизиты книги.
    // Подумайте, как эффективнее передавать экземпляр Book в функцию.

    print_struct(&static_book);
    print_struct(ptr_dynamic_book);

    free(ptr_dynamic_book);

    return 0;
}
