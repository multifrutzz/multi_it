#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char input[64];

    puts("Введите натуральное число N:");
    if (fgets(input, sizeof input, stdin) == NULL) {
        return 1;
    }
    char *start = input + strspn(input, " \t");
    if (!isdigit((unsigned char)*start)) {
        puts("Ошибка: нужно натуральное число.");
        return 1;
    }
    
    char *end;
    errno = 0;
    unsigned long long n = strtoull(start, &end, 10);
    end += strspn(end, " \t\r\n");
    
    if (errno == ERANGE || n == 0 || *end != '\0' ||
        (strchr(input, '\n') == NULL && strlen(input) == sizeof input - 1)) {
            puts("Ошибка: нужно натуральное число.");
            return 1;
    }
    unsigned int k = 1;
    unsigned long long factorial = 1;
    
    while (factorial < n) {
        ++k;
        if (factorial > ULLONG_MAX / k) {
            break;
        }
        factorial *= k;
    }
    
    if (factorial == n) {
        printf("%llu = %u!\n", n, k);
    } else {
        printf("%llu не является факториалом.\n", n);
    }
    return 0;
}