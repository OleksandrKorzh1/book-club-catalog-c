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