#ifndef TEXT_IO_H
#define TEXT_IO_H

#include <wchar.h>

int readString(wchar_t *text, int capacity);
void printString(const wchar_t *text);

#endif