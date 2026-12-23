//
// Created by Oleksandr Korzh on 21/12/2026.
//
#include "utils.h"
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
// zwraca: 1 ok,
// 0 zle/powtorzone id,
// -1 blad pamieci
// 2 niepoprawne dane ksiazki
int add_book(BookNode **head, int id, const char *title, const char *author, const char *genre) {
    if (id <= 0 || find_book_by_id(*head, id) != NULL) {
        return 0;
    }

    if (czy_pusty(title) || czy_pusty(author) || czy_pusty(genre)) {
        return 2;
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

// zmienia tytul, autora i gatunek
int edit_book(BookNode *head, int id, const char *title, const char *author, const char *genre) {
    BookNode *node = find_book_by_id(head, id);
    if (!node) {
        return 0;
    }

    if (!czy_pusty(title)) {
        strncpy(node->data.title, title, MAX_TITLE - 1);
        node->data.title[MAX_TITLE - 1] = '\0';
    }

    if (!czy_pusty(author)) {
        strncpy(node->data.author, author, MAX_AUTHOR - 1);
        node->data.author[MAX_AUTHOR - 1] = '\0';
    }

    if (!czy_pusty(genre)) {
        strncpy(node->data.genre, genre, MAX_GENRE - 1);
        node->data.genre[MAX_GENRE - 1] = '\0';
    }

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

// dodaje recenzje do tablicy dynamicznej ksiazki
// zwraca: 1 ok,
// 0 zla ocena,
// -1 blad pamieci,
// -2 taki nick juz dodal recenzje,
// -3 niepoprawny nick
// -4 pusty komentarz
int add_review(Book *book, const char *nick, int rating, const char *comment) {

    // sprawdzamy nick czytelnika
    if (czy_pusty(nick)) {
        return -3;
    }

    //sprawdzamy komentarz
    if (czy_pusty(comment)) {
        return -4;
    }
    
    //sprawdzamy ocene
    if (!book || rating < 1 || rating > 5) {
        return 0;
    }

    // sprawdzamy czy czytelnik juz nie ocenial tej ksiazki
    for (int i =0; i < book->review_count; i++) {
        if (strcmp(book->reviews[i].nick, nick) == 0) {
            return -2;
        }
    }

    // jak brakuje miejsca to powiekszamy tablice 2 razy
    if (book->review_count == book->review_capacity) {
        int new_capacity = (book->review_capacity == 0) ? 2: book->review_capacity*2;
        Review *tmp=(Review *)realloc(book->reviews,sizeof(Review)*new_capacity);
        if (!tmp) {
            return -1;
        }
        book->reviews = tmp;
        book->review_capacity = new_capacity;
    }

    // wpisujemy nowa recenzje na koniec tablicy
    Review *curr = &book->reviews[book->review_count];
    strncpy(curr->nick, nick,MAX_NICK - 1);
    curr->nick[MAX_NICK - 1] = '\0';
    curr->rating=rating;
    strncpy(curr->comment, comment,MAX_COMMENT - 1);
    curr->comment[MAX_COMMENT - 1] = '\0';

    book->review_count++;
    return 1;
}

// liczy srednia ocen, przez has_reviews mowi czy w ogole byly jakies recenzje
double calculate_average_rating(const Book *book, int *has_reviews) {
    if (!book || book->review_count == 0) {
        if (has_reviews) *has_reviews = 0;
        return 0.0;
    }

    int sum = 0;
    for (int i = 0; i < book->review_count; i++) {
        sum += book->reviews[i].rating;
    }

    if (has_reviews) *has_reviews = 1;
    return (double)sum / book->review_count;
}

// usuwa recenzje po nicku i przesuwa reszte tablicy w lewo
int remove_review_by_nick(Book *book, const char *nick) {
    if (!book) {
        return 0;
    }
    for (int i =0; i < book->review_count; i++) {
        if (strcmp(book->reviews[i].nick, nick) == 0) {
            for (int j=i; j < book->review_count - 1; j++) {
                book->reviews[j] = book->reviews[j + 1];
            }
            book->review_count--;
            return 1;
        }
    }
    return 0;
}

// wypisuje jedna ksiazke (jak show_reviews == 1 to tez jej recenzje)
void print_book(const Book *book, int show_reviews) {
    int has_reviews = 0;
    double avg = calculate_average_rating(book, &has_reviews);

    printf("\n[%d] \"%s\" - %s (%s) | ", book->id, book->title, book->author, book->genre);
    if (has_reviews) {
        printf("Srednia ocena: %.2f (%d rec.)\n", avg, book->review_count);
    } else {
        printf("Brak oceny\n");
    }

    if (show_reviews && book->review_count > 0) {
        printf("  Recenzje:\n");
        for (int i = 0; i < book->review_count; i++) {
            printf("   - %s [%d/5]: %s\n",
                   book->reviews[i].nick,
                   book->reviews[i].rating,
                   book->reviews[i].comment);
        }
    }
}

// wypisuje caly katalog (bez szczegolowych recenzji)
void print_catalog(BookNode *head) {
    if (!head) {
        printf("\nKatalog jest pusty.\n");
        return;
    }
    for (BookNode *curr = head; curr != NULL; curr = curr->next) {
        print_book(&curr->data, 0);
    }
}