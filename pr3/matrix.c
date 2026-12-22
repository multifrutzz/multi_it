#include <stdio.h>
#include <stdlib.h>

void run_matrix(void)
{
    int q[9][11];
    int count = 0;

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 11; j++) {
            q[i][j] = rand() % 101 - 50;
        }
    }

    printf("Матрица Q:\n");
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 11; j++) {
            printf("%4d", q[i][j]);
            if (q[i][j] % 5 == 1) {
                count++;
            }
        }
        printf("\n");
    }

    printf("Количество подходящих элементов: %d\n", count);
}