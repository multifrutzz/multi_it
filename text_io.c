#include "text_io.h"
#include <stdio.h>

int readString(wchar_t *text, int capacity)
{
    if (fgetws(text, capacity, stdin) == NULL) {
        return 0;
    }

    wchar_t *newline = wcschr(text, L'\n');
    if (newline != NULL) {
        *newline = L'\0';
    }

    return 1;
}

void printString(const wchar_t *text)
{
    fputws(text, stdout);
    fputwc(L'\n', stdout);
}