//
// Created by Oleksandr Korzh on 21/12/2026.
//
#include "ksiazka.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// zwalnia tablice recenzji dla jednej ksiazki
static void free_book_reviews(Book *book) {
    if (book->reviews != NULL) {
        free(book->reviews);
        book->reviews = NULL;
    }
    book->review_count = 0;
    book->review_capacity = 0;
}

// czysci cala liste i zwalnia cala pamiec
void free_catalog(BookNode **head) {
    BookNode *curr = *head;
    while (curr != NULL) {
        BookNode *next = curr->next; // zapamietujemy nastepny przed free
        free_book_reviews(&curr->data);
        free(curr);
        curr = next;
    }
    *head = NULL;
}

// szuka ksiazki po id, zwraca wskaznik na wezel albo NULL
BookNode *find_book_by_id(BookNode *head, int id) {
    while (head != NULL) {
        if (head->data.id == id) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}

// dodaje nowa ksiazke na poczatek listy
// zwraca: 1 ok, 0 zle/powtorzone id, -1 blad pamieci
int add_book(BookNode **head, int id, const char *title, const char *author, const char *genre) {
    if (id <= 0 || find_book_by_id(*head, id) != NULL) {
        return 0;
    }

    BookNode *node = (BookNode *)malloc(sizeof(BookNode));
    if (!node) {
        return -1;
    }

    node->data.id = id;
    strncpy(node->data.title, title, MAX_TITLE - 1);
    node->data.title[MAX_TITLE - 1] = '\0';
    strncpy(node->data.author, author, MAX_AUTHOR - 1);
    node->data.author[MAX_AUTHOR - 1] = '\0';
    strncpy(node->data.genre, genre, MAX_GENRE - 1);
    node->data.genre[MAX_GENRE - 1] = '\0';

    // na start bez recenzji
    node->data.reviews = NULL;
    node->data.review_count = 0;
    node->data.review_capacity = 0;

    // wpiecie na poczatek listy
    node->next = *head;
    *head = node;
    return 1;
}

// zmienia tytul, autora i gatunek (id zostaje bez zmian)
int edit_book(BookNode *head, int id, const char *title, const char *author, const char *genre) {
    BookNode *node = find_book_by_id(head, id);
    if (!node) {
        return 0;
    }

    strncpy(node->data.title, title, MAX_TITLE - 1);
    node->data.title[MAX_TITLE - 1] = '\0';
    strncpy(node->data.author, author, MAX_AUTHOR - 1);
    node->data.author[MAX_AUTHOR - 1] = '\0';
    strncpy(node->data.genre, genre, MAX_GENRE - 1);
    node->data.genre[MAX_GENRE - 1] = '\0';
    return 1;
}

// usuwa jedna ksiazke po id
int remove_book_by_id(BookNode **head, int id) {
    BookNode *curr = *head;
    BookNode *prev = NULL;

    while (curr != NULL) {
        if (curr->data.id == id) {
            if (prev == NULL) {
                *head = curr->next; // usuwamy pierwszy element
            } else {
                prev->next = curr->next; // omijamy usuwany element
            }
            free_book_reviews(&curr->data);
            free(curr);
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    return 0; // nie znaleziono
}

// usuwa wszystkie ksiazki z danego gatunku, zwraca ile usunieto
int remove_books_by_genre(BookNode **head, const char *genre) {
    BookNode *curr = *head;
    BookNode *prev = NULL;
    int removed = 0;

    while (curr != NULL) {
        if (strcmp(curr->data.genre, genre) == 0) {
            BookNode *to_delete = curr;
            if (prev == NULL) {
                *head = curr->next;
                curr = *head;
            } else {
                prev->next = curr->next;
                curr = prev->next;
            }
            free_book_reviews(&to_delete->data);
            free(to_delete);
            removed++;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
    return removed;
}