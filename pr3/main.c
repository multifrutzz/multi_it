#include <stdio.h>

int main(void)
{
    int choice;

    puts("1 — Массив R");
    puts("2 — Матрица Q");
    printf("Выберите пункт: ");

    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        puts("Ошибка: введите 1 или 2.");
        return 1;
    }

    return 0;
}