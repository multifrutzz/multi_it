#include <stdio.h>
#include <stdlib.h>

void run_array(void)
{
    int r[38];
    int count = 0;

    for (int i = 0; i < 38; i++) {
        r[i] = rand() % 101 - 50;
    }

    printf("Массив R:\n");
    for (int i = 0; i < 38; i++) {
        printf("%d ", r[i]);
        if (r[i] % 5 == 1) {
            count++;
        }
    }

    printf("\nКоличество подходящих элементов: %d\n", count);
}