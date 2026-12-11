/*
Особенности кода:

1. Формат файла, из которого производится чтение, должен строго соответствовать следующему формату (он же формат записи):
```
name1
     author1
     year1
     price1
     type1

name2
     author2
     year2
     price2
     type2

```

2. В коде практически полностью отсутствует проверки на некорректный ввод, потому что на мой взгляд они 
    очень сильно раздувают код и при этом не помогают отработать навыки (помимо написания if-else и принтов), например
        - нельзя считать картотеку из файла до тех пор, пока не будет создан файл (в случае отсутствия ошибка открытия файла)
        - ошибки при вводе несуществующих книг (в пунктах для редактирования и удаления книг)
        - некорректный ввод во многих полях способен сломать программу


3. Поиск книг (для удаления и редактирования) происходит по связке автор+название, поэтому если есть дубликаты, то будет изменена
    (удалена) только первая совпавшая книга


4. Длины текстовых полей (автор, название, жанр) ограничены 100 символами


5. Сортировка работает только для вывода. То есть она не меняет исходный массив структур
*/






#include "book.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

/*
    ╔═══════════════════════════════╗
    ║          THE BOSS LAB            ║
    ╚═══════════════════════════════╝
         .-=========-.
         ( o )   ( o )
          |/ \___/ \|
           \  | |  /
            \_____/
             |   |
        /----|   |----\
       /     |   |     \.          /|
      /      |___|      \.        / |
     /      /=====\      \.      /  |
    /      |#######|      \.    /___/
   /       |#######|       \.    ||
  /        |#######|        \.   ||
 /         |#######|         \   ||
/          |#######|          \  ||
*/

// Задание 6.1. Создаем «картотеку» книг (структура Book из ЛР5).
// «Картотека» - это массив структур => нужно такой массив создать.
// Замечание: размер массива придется увеличивать по мере добавления книг

// Пользователь должен иметь возможность выполнять
// разные действия с картотекой => нужно такую возможность ему
// предоставить: это может выглядеть как вывод "меню" (перечень
// возможных действий и соответствующих реакций пользователя), например:
// Распечатать содержимое картотеки: карточки книг и номера карточек (1)
// Ввести новую книгу с клавиатуры (2)
// Удалить существующую(ие) (3)
// Редактировать поля "цена" или "категория" (4)
// Записать текущее содержимое картотеки в файл (5)
// Считать из файла содержимое в картотеку (6)
// ... // по желанию можно добавить другие опции
// Выход из программы

// для файлового ввода/вывода используйте функции fprintf и fscanf

// Задание 2. Предоставьте пользователю возможность выводить перечень книг
// в определенном порядке - напишите функцию (функции) сортировки массива
// по любому из полей структуры.
// Замечание: признак "по какому полю сортируем" можно ввести с помощью перечисления (enum)



Book* find_book(char *title, char *author, Book** library_ptr, int library_size){
    Book* book = NULL;
    // проверяем каждую книгу
    for (int i = 0; i < library_size; i++)
    {

        // сравниваем автора
        bool author_equal = true, title_equal = true;
        int j = 0;

        while (true)
        {
            if ((library_ptr[i]->author)[j] != author[j])
            {
                author_equal = false;
                break;
            }
            else if (author[j] == '\0')
            {
                break;
            }
            j++;
        }

        // сравниваем название
        j = 0;
        while (true)
        {
            if ((library_ptr[i]->title)[j] != title[j])
            {
                title_equal = false;
                break;
            }
            else if (title[j] == '\0')
            {
                break;
            }
            j++;
        }

        if (author_equal && title_equal)
        {
            book = library_ptr[i];
            break;
        }
    }
    return book;
}




enum SortField
{
    SORT_TITLE = 1,
    SORT_AUTHOR = 2,
    SORT_YEAR = 3,
    SORT_PRICE = 4,
    SORT_TYPE = 5
};

bool should_swap(Book *a, Book *b, enum SortField field)
{
    switch (field)
    {
    case SORT_TITLE:
        return strcmp(a->title, b->title) > 0;
    case SORT_AUTHOR:
        return strcmp(a->author, b->author) > 0;
    case SORT_YEAR:
        return a->year > b->year;
    case SORT_PRICE:
        return a->price > b->price;
    case SORT_TYPE:
        return strcmp(a->type, b->type) > 0;
    default:
        return false;
    }
}

void sort_library(Book **library_ptr, int library_size, enum SortField field)
{
    for (int i = 0; i < library_size - 1; i++)
    {
        for (int j = 0; j < library_size - i - 1; j++)
        {
            if (should_swap(library_ptr[j], library_ptr[j + 1], field))
            {
                Book *temp = library_ptr[j];
                library_ptr[j] = library_ptr[j + 1];
                library_ptr[j + 1] = temp;
            }
        }
    }
}

void print_library(Book **library_ptr, int library_size)
{
    if (library_size == 0){
        printf("Ваша картотека еще пуста :(");
        return;
    }

    for (int i = 0; i < library_size; i++){
        printf("\n\nКнига №%d: %s\n     автор: %s\n     год издания: %d\n     стоимость: %d\n     жанр: %s\n", i + 1, library_ptr[i]->title, library_ptr[i]->author, library_ptr[i]->year, library_ptr[i]->price, library_ptr[i]->type);

        if (i + 1 != library_size)
        {
            printf("\n-----------------------------------------------------------------------------------------------------------------\n");
        }
    }
}


bool is_book_in_library(Book **library_ptr, int library_size, char* author, char* title){
    for (int i=0; i<library_size; i++){
        if (strcmp(library_ptr[i]->author, author) == 0 && strcmp(library_ptr[i]->title, title) == 0){
            return true;
        }
    }
    return false;
}


// __________________________________________________________________________________________________________________________________________________________________________________________

int main()
{
    int library_size = 0;
    Book **library_ptr = NULL;
    char input = '\0';

    printf("Привет, ты попал в \"Картотеку\" - твою онлайн библиотеку\n\nВ ней ты можешь:\n1. Распечать содержимое всей своей библиотеки\n2. Ввести новую книгу с клавиатуры\n3. Удалить существующую\n4. Редактировать поля \"цена\" или \"категория\" у книг\n5. Записать текущее содержимое картотеки в файл\n6. Считать из файла содержимое в картотеку\n7. Вывести книги в отсортированном формате\n\nДля начала, давай добавим новую книгу (или книги), для этого выбери пункт \"2\" или \"6\". Для выхода из программы введи \"X\"\n\nЯ выбираю: ");
    scanf(" %c", &input);
    printf("\n\n");



    // основной цикл
    while (!(input == 'X' || input == 'x'))
    {


        if (input == '1'){
            print_library(library_ptr, library_size);

// __________________________________________________________________________________________________________________________________________________________________________________________

        }
        else if (input == '2')
        {
            char author[100], title[100];

            printf("Пожалуйста, введите следующие данные о книге: \n");
            printf("    автор: ");
            scanf(" %99[^\n]", author);
            printf("    название: ");
            scanf(" %99[^\n]", title);

            if (is_book_in_library(library_ptr, library_size, author, title))
            {
                printf("Такая книга уже есть в картотеке\n");
            }
            else
            {
                library_size++;
                Book **old_library_ptr = library_ptr;
                library_ptr = malloc(library_size * sizeof(Book *));

                for (int i = 0; i < library_size - 1; i++)
                {
                    library_ptr[i] = old_library_ptr[i];
                }

                library_ptr[library_size - 1] = malloc(sizeof(Book));
                strcpy(library_ptr[library_size - 1]->author, author);
                strcpy(library_ptr[library_size - 1]->title, title);

                printf("    год издания: ");
                scanf("%d", &library_ptr[library_size - 1]->year);
                printf("    цена: ");
                scanf("%d", &library_ptr[library_size - 1]->price);
                printf("    жанр: ");
                scanf(" %99[^\n]", library_ptr[library_size - 1]->type);

                printf("Книга успешно добавлена");
                free(old_library_ptr);
            }
        }


// __________________________________________________________________________________________________________________________________________________________________________________________


        else if (input == '3')
        {
            // узнаем автора и название удаляемой книги
            char author[100], title[100];
            printf("Для удаления книги, необходимо указать:\n");
            printf("    автора: ");
            scanf(" %99[^\n]", author);
            printf("    название: ");
            scanf(" %99[^\n]", title);

            Book* book_to_remove = find_book(title, author, library_ptr, library_size);

            // копируем значения, кроме удаляемой книги
            library_size--;
            Book **old_library_ptr = library_ptr;
            library_ptr = malloc(library_size * sizeof(Book *));

            int i = 0, iteration = 0;
            while (iteration < library_size + 1)
            {
                if (old_library_ptr[iteration] != book_to_remove)
                {
                    library_ptr[i] = old_library_ptr[iteration];
                    i++;
                }
                iteration++;
            }

            printf("Книга успешно найдена и удалена");
            free(old_library_ptr);
            free(book_to_remove);
        }

// __________________________________________________________________________________________________________________________________________________________________________________________
    

        else if (input == '4')
        {
            char question;
            char author[100], title[100];

            printf("Для выполнения данных операций, необходимо знать некоторую информацию о книге\n");
            printf("    автор: ");
            scanf(" %99[^\n]", author);
            printf("    название: ");
            scanf(" %99[^\n]", title);

            Book* book_to_edit = find_book(title, author, library_ptr, library_size);
            
            printf("Вы желаете изменить цену книги? (y/n): ");
            scanf(" %c", &question);

            if (question == 'y')
            {
                int new_price;
                printf("Введите новую желаемую цену: ");
                scanf("%d", &new_price);
                book_to_edit->price = new_price;
                printf("Изменения сохранены\n");
            }

            printf("Вы желаете отредактировать категорию книги? (y/n): ");
            scanf(" %c", &question);

            if (question == 'y')
            {
                char new_type[100];
                printf("Введите новый новую категорию: ");
                scanf(" %99[^\n]", new_type);

                int i = 0;
                while (new_type[i] != '\0')
                {
                    (book_to_edit->type)[i] = new_type[i];
                    i++;
                }
                (book_to_edit->type)[i] = '\0';

                printf("Изменения сохранены\n");
            }
        }

// __________________________________________________________________________________________________________________________________________________________________________________________


        else if (input == '5')
        {
            char filename[100];
            printf("Введите название файла: ");
            scanf("%s", filename);
            FILE *f = fopen(filename, "w");
            for (int i = 0; i < library_size; i++)
            {
                fprintf(f, "%s\n     %s\n     %d\n     %d\n     %s\n\n", library_ptr[i]->title, library_ptr[i]->author, library_ptr[i]->year, library_ptr[i]->price, library_ptr[i]->type);
            }
            fclose(f);
            printf("Данные успешно записаны\n");
        }

// __________________________________________________________________________________________________________________________________________________________________________________________

        else if (input == '6')
        {
            char filename[100];
            printf("Введите название файла: ");
            scanf("%s", filename);
            FILE *f = fopen(filename, "r");

            while (true)
            {
                Book *new_book = malloc(sizeof(Book));

                if (fscanf(f, " %99[^\n] %99[^\n] %d %d %99[^\n]", new_book->title, new_book->author, &new_book->year, &new_book->price, new_book->type) == 5)
                {
                    if (is_book_in_library(library_ptr, library_size, new_book->author, new_book->title))
                    {
                        free(new_book);
                        printf("Считанная книга из файла уже есть в вашей картотеке\n");
                        continue;
                    }

                    library_size += 1;
                    Book **old_library_ptr = library_ptr;
                    library_ptr = malloc(library_size * sizeof(Book *));

                    for (int i = 0; i < library_size - 1; i++)
                    {
                        library_ptr[i] = old_library_ptr[i];
                    }
                    library_ptr[library_size - 1] = new_book;
                    free(old_library_ptr);
                }
                else
                {
                    free(new_book);
                    break;
                }
            }

            fclose(f);


// __________________________________________________________________________________________________________________________________________________________________________________________

        } else if (input == '7') {
            if (library_size == 0){
                printf("Ваша картотека еще пуста :(\n");
            }
            else {
                int choice;
                printf("Выберите поле для сортировки:\n");
                printf("1. Название\n2. Автор\n3. Год издания\n4. Цена\n5. Жанр\nВаш выбор: ");
                scanf("%d", &choice);

                    Book **temp_library = malloc(library_size * sizeof(Book *));
                    for (int i = 0; i < library_size; i++)
                    {
                        temp_library[i] = library_ptr[i];
                    }

                    // сортировка только временного массива
                    sort_library(temp_library, library_size, (enum SortField)choice);
                    printf("\nОтсортированный список книг:\n\n");
                    print_library(temp_library, library_size);

                    free(temp_library);
            }
        }

        printf("\n\n\n_______________________________________________________________________________________________________________________________________________\n\n\n");



        printf("Что дальше?\n\n1. Распечать содержимое всей своей библиотеки\n2. Ввести новую книгу с клавиатуры\n3. Удалить существующую\n4. Редактировать поля \"цена\" или \"категория\" у книг\n5. Записать текущее содержимое картотеки в файл\n6. Считать из файла содержимое в картотеку\n7. Вывести книги в отсортированном формате\n\nДля выхода из программы введи \"X\"\n\nТвой выбор: ");
        scanf(" %c", &input);
        printf("\n\n");
    }


    for (int i = 0; i < library_size; i++) {
        free(library_ptr[i]);
    }   
    free(library_ptr);

}
