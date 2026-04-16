#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>
#include <time.h>
#include <sys/time.h>
#include <math.h>
#define SHM_KEY 0x1234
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
double get_time_in_seconds() {
    struct timeval time;
    gettimeofday(&time, NULL);
    return time.tv_sec + time.tv_usec / 1e6;
}
void multiply_rows(int start_row, int end_row, int size, int** matA, int** matB, int** result) {
    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = 0;
            for (int k = 0; k < size; k++) {
                result[i][j] += matA[i][k] * matB[k][j];
            }
        }
    }
}

int main() {
    int choice;
    printf("Choose the matrix size from the options below:\n");
    printf("1. 50 x 50\n");
    printf("2. 100 x 100\n");
    printf("3. 500 x 500\n");
    scanf("%d", &choice);

    int size;
    if (choice == 1) {
        size = 50;
    } else if (choice == 2) {
        size = 100;
    } else if (choice == 3) {
        size = 500;
    } else {
        printf("Invalid choice!\n");
        return 1;
    }

    printf("Running Parallel Matrix Multiplication for size: %d x %d\n", size, size);
    int** matA = allocate_matrix(size, size);
    int** matB = allocate_matrix(size, size);
    int** result = allocate_matrix(size, size);
    fill_matrix(size, size, matA);
    fill_matrix(size, size, matB);
    int num_processes = 4;
    int rows_per_process = ceil((double)size / num_processes);
    double start = get_time_in_seconds();
    for (int p = 0; p < num_processes; p++) {
        pid_t pid = fork();
        if (pid == 0) {
            int start_row = p * rows_per_process;
            int end_row = (p + 1) * rows_per_process;
            if (end_row > size) end_row = size;

            multiply_rows(start_row, end_row, size, matA, matB, result);
            exit(0);
        } else if (pid < 0) {
            perror("Fork failed");
            free_matrix(matA, size);
            free_matrix(matB, size);
            free_matrix(result, size);
            return 1;
        }
    }
    for (int p = 0; p < num_processes; p++) {
        wait(NULL);
    }
    double end = get_time_in_seconds();
    printf("Time taken for parallel matrix multiplication: %f seconds\n", end - start);
    free_matrix(matA, size);
    free_matrix(matB, size);
    free_matrix(result, size);

    return 0;
}

