//
// Created by marling on 22.12.2026.
//

#include "bledy.h"
#include <stdio.h>

void check_add_book(int wynik) {
    if (wynik == 1) {
        printf("Dodano ksiazke.\n");
    } else if (wynik == 0) {
        printf("Blad: numer musi byc dodatni i unikalny.\n");
    }else if (wynik == 2) printf("Bląd: niepoprawne dane książki.\n");
    else {
        printf("Blad alokacji pamieci.\n");
    }

}

void check_dodanie_recenzji(int wynik) {
    if (wynik == 1) {
        printf("Dodano recenzje.\n");
    } else if (wynik == -2) {
        printf("Blad: ten czytelnik juz zrecenzowal te ksiazke.\n");
    } else if (wynik == 0) {
        printf("Blad: ocena musi byc z zakresu 1-5.\n");
    } else if (wynik == -3) {
        printf("Blad: nick nie moze byc pusty.\n");
    } else if (wynik == -4) {
        printf("Blad: komentarz nie moze byc pusty.\n");
    } else {
        printf("Blad alokacji pamieci.\n");
    }
}

void check_usuniecie_ksiazki(int wynik) {
    if (wynik) {
        printf("Usunieto ksiazke.\n");
    } else {
        printf("Nie znaleziono ksiazki.\n");
    }
}

void check_usuniecie_recenzji(int wynik) {
    if (wynik) {
        printf("Usunieto recenzje.\n");
    } else {
        printf("Nie znaleziono recenzji tego czytelnika.\n");
    }
}

void blad_nie_znaleziono_ksiazki(int id) {
    printf("Nie znaleziono ksiazki o numerze %d.\n", id);
}
