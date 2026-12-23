//
// Created by Oleksandr Korzh on 23/12/2026.
//

#include "utils.h"
#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool czy_pusty(const char *str) {
    if (!str) return true; // zabezpieczenie przed NULL
    while (*str != '\0') {
        if (!isspace((unsigned char)*str)) {
            return false;
        }
        str++;
    }
    return true;
}

// wczytywania napisow ze spacjami
 void read_line(const char *prompt, char *buf, size_t size) {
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
int read_int(const char *prompt) {
    char buf[64];
    char *endptr;

    while (1) {
        read_line(prompt, buf, sizeof(buf));

        // Sprawdamy czy nie wciśnięto samego Entera / spacji
        if (czy_pusty(buf)) {
            printf("Blad: wpisz liczbe calkowita.\n");
            continue;
        }

        // Zamieniamy tekst na long (system dziesiętny)
        long val = strtol(buf, &endptr, 10);

        // Usuwamy spacje na końcu po liczbie
        while (*endptr != '\0' && isspace((unsigned char)*endptr)) {
            endptr++;
        }

        // Jeśli coś zostało po liczbie
        // lub liczba > zakres typu int -> błąd
        if (*endptr != '\0' || val < INT_MIN || val > INT_MAX) {
            printf("Blad: '%s' nie jest poprawna liczba calkowita.\n", buf);
            continue;
        }

        return (int)val;
    }
}