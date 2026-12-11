#ifndef BOOK_H
#define BOOK_H

typedef struct Book {
    char author[100];
    char title[100];
    int price;
    int year;
    char type[100];
} Book;

#endif
