#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

    const char *path = choice == 1 ? "./libarray.so" : "./libmatrix.so";
    const char *name = choice == 1 ? "run_array" : "run_matrix";

    void *library = dlopen(path, RTLD_NOW);
    if (library == NULL) {
        fprintf(stderr, "Не удалось открыть библиотеку: %s\n", dlerror());
        return 1;
    }

    dlerror();
    void (*run)(void) = (void (*)(void))dlsym(library, name);
    const char *error = dlerror();
    if (error != NULL) {
        fprintf(stderr, "Не удалось найти функцию: %s\n", error);
        dlclose(library);
        return 1;
    }

    srand((unsigned)time(NULL));
    run();
    dlclose(library);

    return 0;
}