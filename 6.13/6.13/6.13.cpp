#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <limits.h>

int main() {
    // поддержка русской локализации
    setlocale(LC_ALL, "Russian");

    int n;
    printf("Введите размер квадратной матрицы: ");
    scanf_s("%d", &n);

    // проверка размера матрицы
    if (n <= 0) {
        printf("Ошибка: размер матрицы должен быть положительным числом.\n");
        return 1;
    }

    // память для матрицы
    int** matrix = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        matrix[i] = (int*)malloc(n * sizeof(int));
    }
    printf("Введите элементы матрицы %dx%d:\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("Элемент [%d][%d]: ", i, j);
            scanf_s("%d", &matrix[i][j]);
        }
    }
    // исх. матрица
    printf("\nИсходная матрица:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4d", matrix[i][j]);
        }
        printf("\n");
    }

    // поиск максимального элемента ниже побочной диагонали
    int max_below_secondary = INT_MIN;
    int found = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // элементы ниже побочной диагонали удовлетворяют условию
            if (i + j > n - 1) {
                if (matrix[i][j] > max_below_secondary) {
                    max_below_secondary = matrix[i][j];
                    found = 1;
                }
            }
        }
    }

    // вывод результата
    if (found) {
        printf("\nМаксимальный элемент ниже побочной диагонали: %d\n", max_below_secondary);
    }
    else {
        printf("\nНиже побочной диагонали нет элементов.\n");
    }

    // показывает матрицу и побочную диагональку
    printf("\nПобочная диагональ (отмечена *):\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i + j == n - 1) {
                printf("%4c", '*');
            }
            else {
                printf("%4d", matrix[i][j]);
            }
        }
        printf("\n");
    }

    // освобождение памяти
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);

    printf("\nНажмите любую клавишу для выхода...");
    getchar();
    getchar();

    return 0;
}