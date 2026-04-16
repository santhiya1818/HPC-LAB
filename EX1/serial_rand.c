#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
int** allocate_matrix(int rows, int cols) {
    int** matrix = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
    }
    return matrix;
}
void free_matrix(int** matrix, int rows) {
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
}
void fill_matrix(int rows, int cols, int** matrix) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 10;
        }
    }
}
void serial_matrix_multiplication(int size, int** matA, int** matB, int** result) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = 0;
            for (int k = 0; k < size; k++) {
                result[i][j] += matA[i][k] * matB[k][j];
            }
        }
    }
}
double get_time_in_seconds() {
    struct timeval time;
    gettimeofday(&time, NULL);
    return time.tv_sec + time.tv_usec / 1e6; // Seconds + Microseconds
}
int main() {
    int choice;
    printf("Choose the matrix size from the options below:\n");
    printf("1. 50 x 50\n");
    printf("2. 100 x 100\n");
    printf("3. 500 x 500\n");
    printf("Enter the choice:");
    scanf("%d", &choice);
    int size;
    if (choice == 1) {
        size = 50;
    } else if (choice == 2) {
        size = 100;
    } else if (choice == 3) {
        size = 500;
    } else {
        printf("Invalid choice! Exiting...\n");
        return 1;
    }
    printf("Running Serial Matrix Multiplication for size: %d x %d\n", size, size);
    int** matA = allocate_matrix(size, size);
    int** matB = allocate_matrix(size, size);
    int** result = allocate_matrix(size, size);
    fill_matrix(size, size, matA);
    fill_matrix(size, size, matB);
    double start = get_time_in_seconds();
    serial_matrix_multiplication(size, matA, matB, result);
    double end = get_time_in_seconds();
    printf("\nTime taken for serial matrix multiplication: %f seconds\n", end - start);
    free_matrix(matA, size);
    free_matrix(matB, size);
    free_matrix(result, size);

    return 0;
}

