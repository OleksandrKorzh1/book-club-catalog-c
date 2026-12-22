//
// Created by Oleksandr Korzh on 21/12/2026.
//
#ifndef KSIAZKA_H
#define KSIAZKA_H

#define MAX_TITLE   101
#define MAX_AUTHOR  81
#define MAX_GENRE   41
#define MAX_NICK    41
#define MAX_COMMENT 151

// pojedyncza recenzja czytelnika
typedef struct {
    char nick[MAX_NICK];
    int rating; // ocena od 1 do 5
    char comment[MAX_COMMENT];
} Review;

// dane ksiazki + dynamiczna tablica jej recenzji
typedef struct {
    int id; // unikalne, dodatnie, niezmienne
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    char genre[MAX_GENRE];
    Review *reviews;
    int review_count;    // ile jest obecnie recenzji
    int review_capacity; // ile miejsca jest zaalokowane w tablicy
} Book;

// wezel listy jednokierunkowej
typedef struct BookNode {
    Book data;
    struct BookNode *next;
} BookNode;

// operacje na liscie ksiazek
void free_catalog(BookNode **head);
BookNode *find_book_by_id(BookNode *head, int id);
int add_book(BookNode **head, int id, const char *title, const char *author, const char *genre);
int edit_book(BookNode *head, int id, const char *title, const char *author, const char *genre);
int remove_book_by_id(BookNode **head, int id);
int remove_books_by_genre(BookNode **head, const char *genre);

// srednia i wypisywanie
double calculate_average_rating(const Book *book, int *has_reviews);
void print_book(const Book *book, int show_reviews);
void print_catalog(BookNode *head);

//operacje na recenzjach
int add_review(Book *book, const char *nick, int rating , const char *comment);
int remove_review_by_nick(Book *book, const char *nick);
#endif //KSIAZKA_H
