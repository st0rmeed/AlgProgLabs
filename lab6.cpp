#include "book.h"
#include <stdio.h>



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



int main()
{
    int library_size = 0;
    Book** library_ptr = new Book*[0];
    char input = '\0';


    // приветствие
    printf("Привет, ты попал в \"Картотеку\" - твою онлайн библиотеку\n\nВ ней ты можешь:\n1. Распечать содержимое всей своей библиотеки\n2. Ввести новую книгу с клавиатуры\n3. Удалить существующую\n4. Редактировать поля \"цена\" или \"категория\" у книг\n5. Записать текущее содержимое картотеки в файл\n6. Считать из файла содержимое в картотеку\n\nДля начала, давай добавим новую книгу (или книги), для этого выбери пункт \"2\" или \"6\". Для выхода из программы введи \"X\"\n\nЯ выбираю: ");
    scanf(" %c", &input);
    printf("\n\n");

    

    // основной цикл
    while (not(input == 'X' or input == 'Х'))
    {

        



        if (input == '1'){
            if (library_size == 0){
                printf("Ваша картотека еще пуста :(");
            } else {
                for (int i=0; i < library_size; i++){
                    printf("Книга №%d: %s\n     автор: %s\n     год издания: %d\n     стоимость: %d\n     жанр: %s\n", i+1, library_ptr[i] -> title, library_ptr[i] -> author, library_ptr[i] -> year, library_ptr[i] -> price, library_ptr[i] -> type);

                    if (i + 1 != library_size){
                        printf("\n-----------------------------------------------------------------------------------------------------------------\n");
                    }
                    
                }
            }





        } else if (input == '2'){
            library_size++;
            Book** old_library_ptr = library_ptr; 
            library_ptr = new Book*[library_size];

            for (int i=0; i < library_size - 1; i++){
                library_ptr[i] = old_library_ptr[i];
            }

            library_ptr[library_size-1] = new Book;

            printf("Пожалуйста, введите следующие данные о книге: \n");
            printf("    автор: ");
            scanf(" %99[^\n]", library_ptr[library_size-1] -> author);
            printf("    название: ");
            scanf(" %99[^\n]", library_ptr[library_size-1] -> title);
            printf("    год издания: ");
            scanf("%d", &library_ptr[library_size-1] -> year);
            printf("    цена: ");
            scanf("%d", &library_ptr[library_size-1] -> price);
            printf("    жанр: ");
            scanf(" %99[^\n]", library_ptr[library_size-1] -> type);

            printf("Книга успешно добавлена");
            delete[] old_library_ptr;

            

            
        } else if (input == '3'){
            Book* book_to_remove;

            // узнаем автора и название удаляемой книги
            char author[100], title[100];
            printf("Для удаления книги, необходимо указать:\n");
            printf("    автора: ");
            scanf(" %99[^\n]", author);
            printf("    название: ");
            scanf(" %99[^\n]", title);

            bool has_deletion = false;
            // проверяем каждую книгу
            for (int i=0; i < library_size; i++){

                // сравниваем автора
                bool author_equal=true, title_equal=true; 
                int j = 0;

                while(true)
                {                
                    if ((library_ptr[i] -> author)[j] != author[j]){
                        author_equal = false;
                        break;
                    } else if (author[j] == '\0'){
                        break;
                    }    
                    j++;
                }

                // сравниваем название
                j = 0;
                while(true)
                {                
                    if ((library_ptr[i] -> title)[j] != title[j]){
                        title_equal = false;
                        break;
                    } else if (title[j] == '\0'){
                        break;
                    }    
                    j++;
                }

                if (author_equal and title_equal){
                    book_to_remove = library_ptr[i];
                    has_deletion = true;
                    break;
                }
            }

            
            // копируем значения, кроме удаляемой книги

            if (not has_deletion){
                printf("К сожалению, книга с такими параметрами не найдена");
            } else
            {
                library_size --;
                Book** old_library_ptr = library_ptr; 
                library_ptr = new Book*[library_size];

                int i=0, iteration=0;
                while (iteration < library_size + 1)
                {
                    if (old_library_ptr[iteration] != book_to_remove){
                        library_ptr[i] = old_library_ptr[iteration];
                        i++;
                    }
                    iteration++;
                }

                printf("Книга успешно найдена и удалена");
                delete[] old_library_ptr;
                delete book_to_remove;
            }
            

            



        } else if (input == '4'){
            Book* book_to_edit;
            char question;
            char author[100], title[100];

            printf("Для выполнения данных операций, необходимо знать некоторую информацию о книге\n");
            printf("    автор: ");
            scanf(" %99[^\n]", author);
            printf("    название: ");
            scanf(" %99[^\n]", title);

            // ищем нужную книигу
            bool book_found = false;
            // проверяем каждую книгу
            for (int i=0; i < library_size; i++){

                // сравниваем автора
                bool author_equal=true, title_equal=true; 
                int j = 0;

                while(true)
                {                
                    if ((library_ptr[i] -> author)[j] != author[j]){
                        author_equal = false;
                        break;
                    } else if (author[j] == '\0'){
                        break;
                    }    
                    j++;
                }

                // сравниваем название
                j = 0;
                while(true)
                {                
                    if ((library_ptr[i] -> title)[j] != title[j]){
                        title_equal = false;
                        break;
                    } else if (title[j] == '\0'){
                        break;
                    }    
                    j++;
                }

                if (author_equal and title_equal){
                    book_to_edit = library_ptr[i];
                    book_found = true;
                    break;
                }
            }

            if (book_found){
                printf("Вы желаете изменить цену книги? (y/n): ");
                scanf(" %c", &question);
                
                if (question == 'y'){
                    int new_price;
                    printf("Введите новую желаемую цену: ");
                    scanf("%d", &new_price);
                    book_to_edit -> price = new_price;
                    printf("Изменения сохранены\n");
                }

                printf("Вы желаете отредактировать категорию книги? (y/n): ");
                scanf(" %c", &question);
                
                if (question == 'y'){
                    char new_type[100];
                    printf("Введите новый новую категорию: ");
                    scanf(" %99[^\n]", new_type);
                    
                    int i=0;
                    while (new_type[i] != '\0')
                    {
                        (book_to_edit -> type)[i] = new_type[i];
                        i++;
                    }
                    (book_to_edit -> type)[i] = '\0';
                    

                    printf("Изменения сохранены\n");
                }
            } else {
                printf("Введенная книга не найдена\n");
            }
            
            
            





        } else if (input == '5'){
            FILE* f = fopen("data.txt", "w");
            for (int i=0; i < library_size; i++){
                fprintf(f, "%s\n     %s\n     %d\n     %d\n     %s\n\n", library_ptr[i]->title, library_ptr[i]->author, library_ptr[i]->year, library_ptr[i]->price, library_ptr[i]->type);
            }
            fclose(f);




        } else if (input == '6'){
            char filename[100];
            printf("Введите название файла: ");
            scanf("%s", filename);
            FILE* f = fopen(filename, "r");

            while (true)
            {
                Book* new_book = new Book;

                if (fscanf(f, " %99[^\n] %99[^\n] %d %d %99[^\n]", new_book->title, new_book->author, &new_book->year, &new_book->price, new_book->type) == 5){
                    library_size += 1;
                    Book** old_library_ptr = library_ptr;
                    library_ptr = new Book* [library_size];

                    for (int i=0; i < library_size-1; i++){
                        library_ptr[i] = old_library_ptr[i];
                    }
                    library_ptr[library_size-1] = new_book;
                    delete[] old_library_ptr;
                } else {
                    delete new_book;
                    break;
                }
                
            }

            fclose(f);
            




        } else
        {
            printf("Ввод нераспознан\n");
        }

        printf("\n\n\n-----------------------------------------------------------------------------------------------------------\n\n\n");

        printf("Что дальше?\n\n1. Распечать содержимое всей своей библиотеки\n2. Ввести новую книгу с клавиатуры\n3. Удалить существующую\n4. Редактировать поля \"цена\" или \"категория\" у книг\n5. Записать текущее содержимое картотеки в файл\n6. Считать из файла содержимое в картотеку\n\nДля выхода из программы введи \"X\"\n\nТвой выбор: ");
        scanf(" %c", &input);
        printf("\n\n");
    }
    





// __________________________________________________________________________________________________________________________________________________________________________________________









    // Задание 2. Предоставьте пользователю возможность выводить перечень книг
    // в определенном порядке - напишите функцию (функции) сортировки массива
    // по любому из полей структуры.
    // Замечание: признак "по какому полю сортируем" можно ввести с помощью перечисления (enum)
}