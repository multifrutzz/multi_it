#include <stdio.h>
#include <string.h>

#define SIZE 256

static int readString(char str[], int size)
{
    if (fgets(str, size, stdin) == NULL) {
        return 0;
    }

    size_t length = strcspn(str, "\n");
    if (str[length] == '\0' && length == (size_t)size - 1) {
        int next = getchar();
        if (next != '\n' && next != EOF) {
            puts("Ошибка: строка слишком длинная.");
            return 0;
        }
    }

    str[length] = '\0';
    return 1;
}

static void printString(const char str[])
{
    puts(str);
}

static int isCorrect(const char str[])
{
    char stack[SIZE];
    int count = 0;

    for (int i = 0; str[i] != '\0'; ++i) {
        char ch = str[i];

        if (ch == '(' || ch == '[' || ch == '{') {
            stack[count++] = ch;
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (count == 0) {
                return 0;
            }

            char opening = stack[--count];
            if ((ch == ')' && opening != '(') ||
                (ch == ']' && opening != '[') ||
                (ch == '}' && opening != '{')) {
                return 0;
            }
        }
    }

    return count == 0;
}

int main(void)
{
    char str[SIZE];

    puts("Введите строку:");
    if (!readString(str, SIZE)) {
        return 1;
    }

    puts("Введённая строка:");
    printString(str);

    if (isCorrect(str)) {
        puts("Правильное скобочное выражение.");
    } else {
        puts("Неправильное скобочное выражение.");
    }

    return 0;
}