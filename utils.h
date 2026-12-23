//
// Created by Oleksandr Korzh on 23/12/2026.
//

#ifndef UTILS_H
#define UTILS_H
#include <stdbool.h>
#include <stddef.h>

bool czy_pusty (const char *str);
void read_line(const char *prompt, char *buf, size_t size);
int read_int(const char *prompt);

#endif //UTILS_H
