#include "text_io.h"

#include <locale.h>
#include <stdio.h>
#include <wctype.h>

static void capitalizeAfterDots(wchar_t *text)
{
    int afterDot = 0;

    for (int i = 0; text[i] != L'\0'; i++) {
        if (text[i] == L'.') {
            afterDot = 1;
        } else if (afterDot && iswalpha(text[i])) {
            text[i] = towupper(text[i]);
            afterDot = 0;
        }
    }
}

int main(void)
{
    wchar_t text[1024];

    if (setlocale(LC_CTYPE, "C.UTF-8") == NULL) {
        fputs("Не удалось включить локаль UTF-8.\n", stderr);
        return 1;
    }

    fputws(L"Введите строку:\n", stdout);
    fflush(stdout);

    if (!readString(text, 1024)) {
        return 1;
    }

    capitalizeAfterDots(text);
    printString(text);
    return 0;
}