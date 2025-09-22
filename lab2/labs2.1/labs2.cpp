#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

void multiply(int n) {

    // Выделение памяти под матрицы с проверкой
    double** A = (double**)malloc(n * sizeof(double*));
    double** B = (double**)malloc(n * sizeof(double*));
    double** C = (double**)malloc(n * sizeof(double*));

    if (A == NULL || B == NULL || C == NULL) {
        printf("Ошибка: не удалось выделить память для указателей матриц %d x %d\n", n, n);
        free(A); free(B); free(C);
        return;
    }

    // Выделение памяти для строк матриц
    int allocation_failed = 0;
    for (int i = 0; i < n; i++) {
        A[i] = (double*)malloc(n * sizeof(double));
        B[i] = (double*)malloc(n * sizeof(double));
        C[i] = (double*)malloc(n * sizeof(double));

        if (A[i] == NULL || B[i] == NULL || C[i] == NULL) {
            printf("Ошибка: не удалось выделить память для строки %d матрицы %d x %d\n", i, n, n);
            allocation_failed = 1;
            break;
        }
    }

    if (allocation_failed) {
        // Освобождаем уже выделенную память
        for (int i = 0; i < n; i++) {
            if (A[i]) free(A[i]);
            if (B[i]) free(B[i]);
            if (C[i]) free(C[i]);
        }
        free(A); free(B); free(C);
        return;
    }

    // Заполнение случайными числами
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            A[i][j] = rand() % 100;
            B[i][j] = rand() % 100;
            C[i][j] = 0;
        }

    // Засекаем время
    clock_t start = clock();

    // Классическое перемножение матриц
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++)
                C[i][j] += A[i][k] * B[k][j];

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Размер матрицы: %d x %d | Время выполнения: %.3f секунд\n", n, n, time_spent);

    // Освобождение памяти
    for (int i = 0; i < n; i++) {
        free(A[i]); free(B[i]); free(C[i]);
    }
    free(A); free(B); free(C);
}

// Альтернативная реализация с одним большим массивом
void multiply_optimized(int n) {
   

    // Выделяем память одним блоком
    double* A_block = (double*)malloc(3 * n * n * sizeof(double));
    if (A_block == NULL) {
        printf("Ошибка: не удалось выделить %lu байт\n", 3L * n * n * sizeof(double));
        return;
    }

    double* B_block = A_block + n * n;
    double* C_block = B_block + n * n;

    // Заполнение
    for (int i = 0; i < n * n; i++) {
        A_block[i] = rand() % 100;
        B_block[i] = rand() % 100;
        C_block[i] = 0;
    }

    // Умножение
    clock_t start = clock();

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0;
            for (int k = 0; k < n; k++) {
                sum += A_block[i * n + k] * B_block[k * n + j];
            }
            C_block[i * n + j] = sum;
        }
    }

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Размер матрицы: %d x %d | Время выполнения: %.3f секунд\n", n, n, time_spent);

    free(A_block);
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    // Более реалистичные размеры
    int sizes[] = { 100, 200, 400, 1000 };
    int count = sizeof(sizes) / sizeof(sizes[0]);

    printf("Замер времени перемножения квадратных матриц\n\n");

    for (int i = 0; i < count; i++) {
        multiply(sizes[i]);
    }

    // Пробуем оптимизированный вариант для больших размеров
    int large_sizes[] = { 2000, 4000, 10000 };
    for (int i = 0; i < 3; i++) {
        multiply_optimized(large_sizes[i]);
    }

    printf("\nТеоретическая сложность алгоритма: O(n^3)\n");

    return 0;
}