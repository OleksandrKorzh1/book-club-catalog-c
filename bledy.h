//
// Created by marling on 22.12.2026.
//

#ifndef BLEDY_H
#define BLEDY_H
#include "ksiazka.h"

// obsluga komunikatow dla operacji na katalogu
void check_dodanie_ksiazki(int wynik);
void check_dodanie_recenzji(int wynik);
void check_usuniecie_ksiazki(int wynik);
void check_usuniecie_recenzji(int wynik);
void blad_nie_znaleziono_ksiazki(int id);


#endif //BLEDY_H
