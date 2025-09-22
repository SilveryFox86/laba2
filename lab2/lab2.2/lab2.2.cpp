#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <string.h>

// Функции генерации массивов
void generateRandom(int* arr, int n, int maxValue) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % maxValue;
    }
}

void generateAscending(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = i;
    }
}

void generateDescending(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = n - i;
    }
}

void generateHalfAscHalfDesc(int* arr, int n) {
    int mid = n / 2;
    for (int i = 0; i < mid; i++) {
        arr[i] = i;
    }
    for (int i = mid; i < n; i++) {
        arr[i] = n - (i - mid) - 1;
    }
}

// Функция для создания копии массива
int* copyArray(int* original, int n) {
    int* copy = (int*)malloc(n * sizeof(int));
    if (copy == NULL) {
        printf("Ошибка выделения памяти!\n");
        exit(1);
    }
    memcpy(copy, original, n * sizeof(int));
    return copy;
}

// Функция для проверки отсортированности массива
int isSorted(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return 0;
        }
    }
    return 1;
}

// Функция сравнения для qsort
int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

// --- Методы сортировки ---

// 1. QuickSort с итеративным подходом (без рекурсии)
void quickSortIterative(int* arr, int low, int high) {
    // Создаем стек для хранения границ
    int* stack = (int*)malloc((high - low + 1) * sizeof(int));
    if (stack == NULL) return;

    int top = -1;

    // Помещаем начальные границы в стек
    stack[++top] = low;
    stack[++top] = high;

    while (top >= 0) {
        // Извлекаем границы
        high = stack[top--];
        low = stack[top--];

        // Разделяем массив и получаем опорный элемент
        int pivot = arr[high];
        int i = low - 1;

        for (int j = low; j < high; j++) {
            if (arr[j] <= pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }

        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;

        int pi = i + 1;

        // Если есть элементы слева от опорного, помещаем левую часть в стек
        if (pi - 1 > low) {
            stack[++top] = low;
            stack[++top] = pi - 1;
        }

        // Если есть элементы справа от опорного, помещаем правую часть в стек
        if (pi + 1 < high) {
            stack[++top] = pi + 1;
            stack[++top] = high;
        }
    }

    free(stack);
}

void quickSortWrapper(int* arr, int n) {
    quickSortIterative(arr, 0, n - 1);
}

// 2. ShellSort
void shellSort(int* arr, int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

// 3. QSort (стандартная функция)
void qsortWrapper(int* arr, int n) {
    qsort(arr, n, sizeof(int), compare);
}
// Функция тестирования сортировки
void testSorting(int* original, int n, const char* arrayType) {
    printf("\n=== %s массив ===\n", arrayType);
    printf("Исходный: ");
    for (int i = 0; i < (n > 10 ? 10 : n); i++) {
        printf("%d ", original[i]);
    }
    if (n > 10) printf("...");
    printf("\n");

    // Создаем копии для каждого метода сортировки
    int* copy1 = copyArray(original, n);
    int* copy2 = copyArray(original, n);
    int* copy3 = copyArray(original, n);

    clock_t start, end;
    double time_taken;

    // QuickSort
    start = clock();
    quickSortWrapper(copy1, n);
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("QuickSort: %.6f сек, отсортирован: %s\n",
        time_taken, isSorted(copy1, n) ? "да" : "нет");

    // ShellSort
    start = clock();
    shellSort(copy2, n);
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("ShellSort: %.6f сек, отсортирован: %s\n",
        time_taken, isSorted(copy2, n) ? "да" : "нет");

    // QSort
    start = clock();
    qsortWrapper(copy3, n);
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("QSort:    %.6f сек, отсортирован: %s\n",
        time_taken, isSorted(copy3, n) ? "да" : "нет");

    // Освобождаем память
    free(copy1);
    free(copy2);
    free(copy3);
}

int main() {
    srand(time(NULL));
    setlocale(LC_ALL, "Russian");

    int n = 10000; // Больший размер для демонстрации производительности
    int* arr = (int*)malloc(n * sizeof(int));

    if (arr == NULL) {
        printf("Ошибка выделения памяти!\n");
        return 1;
    }

    printf("Тестирование методов сортировки на массиве из %d элементов\n", n);

    // Тестируем на разных типах массивов
    generateRandom(arr, n, 10000);
    testSorting(arr, n, "Случайный");

    generateAscending(arr, n);
    testSorting(arr, n, "Возрастающий");

    generateDescending(arr, n);
    testSorting(arr, n, "Убывающий");

    generateHalfAscHalfDesc(arr, n);
    testSorting(arr, n, "Половина возрастающая/убывающая");

    free(arr);
    return 0;
}