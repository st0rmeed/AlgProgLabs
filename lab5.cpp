#include <math.h>
#include "book.h"
#include <stdio.h>


// 1
double sum(double a, double b){return a + b;}
double sub(double a, double b){return a - b;}
double mul(double a, double b){return a * b;}
double division(double a, double b){return a / b;} // статический анализатор жалуется на название `div`
double degree(double a, double b){return pow(a, b);}




void print_struct(Book* book){
    printf("author: %s\n  title: %s\n  price: %d\n  year: %d\n  type: %s\n\n\n", book -> author, book -> title, book -> price, book -> year, book -> type);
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
        (вывод) 5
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

    while (not(text[0] == 'x' and text[1] == '\0'))
    {
        if (sscanf(text, "%99s %c %99s", temp_num1, &operation, temp_num2) != 3) {
            printf("incorrect input, please try again\n");
            scanf(" %99[^\n]", text);
            continue;
        }

        // первое число
        if (temp_num1[0] == 'A' && temp_num1[1] == 'N' && temp_num1[2] == 'S' && temp_num1[3] == '\0') {
            num1 = result;
        } else {
            if (sscanf(temp_num1, "%lf", &num1) != 1) {
                printf("incorrect input, please try again\n");
                scanf(" %99[^\n]", text);
                continue;
            } 
        }

        // второе число
        if (temp_num2[0] == 'A' && temp_num2[1] == 'N' && temp_num2[2] == 'S' && temp_num2[3] == '\0') {
            num2 = result;
        } else {
            if (sscanf(temp_num2, "%lf", &num2) != 1) {
                printf("incorrect input, please try again\n");
                scanf(" %99[^\n]", text);
                continue;
            } 
        }


        if (operation == '+'){
            result = sum(num1, num2);
            printf("result: %lf \n", result);
        } else if (operation == '-'){
            result = sub(num1, num2);
            printf("result: %lf \n", result);
        } else if (operation == '*'){
            result = mul(num1, num2);
            printf("result: %lf \n", result);
        } else if (operation == '/'){
            result = division(num1, num2);
            printf("result: %lf \n", result);
        } else if (operation == '^') {
            result = degree(num1, num2);
            printf("result: %f\n", result);
        } else {
            printf("incorrect input, please try again\n");
        }


        scanf(" %99[^\n]", text);
    }

    printf("bye bye\n\n");
    

    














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

    // --- Задание 3. Массивы указателей на функцию ---
    // Напишите несколько функций вида
    // int calcNumber(int);
    // int calcAnotherNumber(int);
    // и так далее

    // Объявите и проинициализируйте массив указателей на функции.
    // Вызовите различные функции из массива












    // --- Задание 4. Структуры ---
    // Задание 4a. Объявите структуру Book, описывающую книгу
    // (автор, заглавие, год издания, цена, категория…).
    // Подумайте, какого типа могут быть поля структуры.
    // Объявление структуры рекомендуется выносить в заголовочный файл.

    // date.h







    // Задание 4б. Создайте разными способами (статический, динамический)
    // экземпляры (объекты) типа Book
    Book static_book = {};
    Book *ptr_dynamic_book = new Book{}; 







    // Задание 4в. Заполните поля созданных объектов.
    // Напоминание: в строках нужна "защита" от выхода за границы массива.


    // хочется вынести в отдельный код функцию копирования, но в задании не просят этого...
    char static_book_author[] = "Пушкин";
    char static_book_type[] = "Роман";
    char static_book_title[] = "Капитанская дочка";
    for (int i=0; i<sizeof(static_book_author) && i < sizeof(static_book.author); i++){
        static_book.author[i] = static_book_author[i];
    }
        for (int i=0; i<sizeof(static_book_title) && i < sizeof(static_book.title); i++){
        static_book.title[i] = static_book_title[i];
    }
    for (int i=0; i<sizeof(static_book_type) && i < sizeof(static_book.type); i++){
        static_book.type[i] = static_book_type[i];
    }
    static_book.year = 1900;
    static_book.price = 2222;


    char dynamic_book_author[] = "Полевой";
    char dynamic_book_title[] = "Повесть о настоящем человеке";
    char dynamic_book_type[] = "Повесть";
    for (int i=0; i < sizeof(dynamic_book_author) && i < sizeof(static_book.author); i++){
        ptr_dynamic_book -> author[i] = dynamic_book_author[i];
    }    
    for (int i=0; i < sizeof(dynamic_book_title) && i < sizeof(static_book.title); i++){
        ptr_dynamic_book -> title[i] = dynamic_book_title[i];
    }    
    for (int i=0; i < sizeof(dynamic_book_type) && i < sizeof(static_book.type); i++){
        ptr_dynamic_book -> type[i] = dynamic_book_type[i];
    }    
    ptr_dynamic_book -> year = 1990;
    ptr_dynamic_book -> price = 3333;


    




    // Задание 4г. Напишите функцию, выводящую на экран реквизиты книги.
    // Подумайте, как эффективнее передавать экземпляр Book в функцию.
    
    print_struct(&static_book);
    print_struct(ptr_dynamic_book);

    delete ptr_dynamic_book;

    return 0;
}