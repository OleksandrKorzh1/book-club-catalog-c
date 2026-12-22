//
// Created by Oleksandr Korzh on 21/12/2026.
//
#include "ksiazka.h"
#include <stdio.h>
#include "stdlib.h"
#include "string.h"

// pomocnicza funkcja do wczytywania napisow ze spacjami
static void read_line(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    if (fgets(buf, (int)size, stdin)) {
        size_t len = strlen(buf);
        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
            buf[--len] = '\0';
        }
    } else {
        buf[0] = '\0';
    }
}

// wczytuje inta (przez read_line zeby nie zostawiac \n w buforze)
static int read_int(const char *prompt) {
    char buf[64];
    read_line(prompt, buf, sizeof(buf));
    return atoi(buf);
}

static void print_menu() {
    printf("\n=== KATALOG KSIAZEK (%s) ===\n");
    printf("1. Dodaj ksiazke\n");//+
    printf("2. Wyswietl caly katalog\n");//+
    printf("3. Wyszukaj ksiazke po numerze katalogowym (z recenzjami)\n");//+
    printf("4. Modyfikuj dane ksiazki (bez numeru)\n");//+
    printf("5. Dodaj recenzje do ksiazki\n");//+
    printf("6. Usun ksiazke po numerze katalogowym\n");//+
    printf("7. Usun recenzje po pseudonimie czytelnika\n");//+
    printf("8. Usun wszystkie ksiazki z podanego gatunku\n");//+
    printf("0. Wyjscie\n");
}
int main(void) {
    BookNode *catalog = NULL;
    int choice;
    do {
        print_menu();
        choice=read_int("Wybor:");
        switch (choice) {
            case 0:
                printf("Zamykanie programu...\n");
                break;
            case 1: {
                int id=read_int("nr katalogowy:");
                char title[MAX_TITLE],author[MAX_AUTHOR],genre[MAX_GENRE];
                read_line("Tytul:",title,sizeof(title));
                read_line("Autor:",author,sizeof(author));
                read_line("Gatunek:",genre,sizeof(genre));

                int res=add_book(&catalog,id,title,author,genre);
                if (res==1) printf("Dodano książke\n");
                else if (res==0) printf("Bląd: numer musi być dodatni i unikalny.\n");
                else printf("Bląd pamięci.\n");
                break;
            }
            case 2:
                print_catalog(catalog);
                break;
            case 3: {
                int id = read_int("Podaj numer katalogowy: ");
                BookNode *node = find_book_by_id(catalog, id);
                if (node) print_book(&node->data, 1);
                else printf("Nie znaleziono ksiazki o numerze %d.\n", id);
                break;
            }
            case 4: {
                int id = read_int("Podaj numer katalogowy ksiazki do edycji: ");
                if (!find_book_by_id(catalog, id)) {
                    printf("Nie znaleziono ksiazki.\n");
                    break;
                }
                char title[MAX_TITLE], author[MAX_AUTHOR], genre[MAX_GENRE];
                read_line("Nowy tytul: ", title, sizeof(title));
                read_line("Nowy autor: ", author, sizeof(author));
                read_line("Nowy gatunek: ", genre, sizeof(genre));
                edit_book(catalog, id, title, author, genre);// BAG: nie może byc pusty
                printf("Zaktualizowano dane ksiazki.\n");
                break;
            }
            case 5: {
                int id = read_int("Numer katalogowy ksiazki: ");
                BookNode *node = find_book_by_id(catalog, id);
                if (!node) {
                    printf("Nie znaleziono ksiazki.\n");
                    break;
                }
                char nick[MAX_NICK], comment[MAX_COMMENT];
                read_line("Pseudonim czytelnika: ", nick, sizeof(nick));
                int rating = read_int("Ocena (1-5): ");
                read_line("Komentarz: ", comment, sizeof(comment));

                int res = add_review(&node->data, nick, rating, comment);//nie dodało recenzji
                if (res == 1) printf("Dodano recenzje.\n");
                else if (res == -2) printf("Blad: ten czytelnik juz zrecenzowal te ksiazke.\n");
                else if (res == 0) printf("Blad: ocena musi byc z zakresu 1-5.\n");
                else printf("Blad alokacji pamieci.\n");
                break;
            }
            case 6: {
                int id = read_int("Numer katalogowy do usuniecia: ");
                if (remove_book_by_id(&catalog, id)) printf("Usunieto ksiazke.\n");
                else printf("Nie znaleziono ksiazki.\n");
                break;
            }
            case 7: {
                int id = read_int("Numer katalogowy ksiazki: ");
                BookNode *node = find_book_by_id(catalog, id);
                if (!node) {
                    printf("Nie znaleziono ksiazki.\n");
                    break;
                }
                char nick[MAX_NICK];
                read_line("Pseudonim czytelnika do usuniecia recenzji: ", nick, sizeof(nick));
                if (remove_review_by_nick(&node->data, nick)) printf("Usunieto recenzje.\n");
                else printf("Nie znaleziono recenzji tego czytelnika.\n");
                break;
            }
            case 8: {
                char genre[MAX_GENRE];
                read_line("Podaj gatunek do usuniecia: ", genre, sizeof(genre));
                int count = remove_books_by_genre(&catalog, genre);
                printf("Usunieto ksiazek: %d\n", count);
                break;
            }
        }
    }while (choice != 0);
    free_catalog(&catalog);
    return 0;

}