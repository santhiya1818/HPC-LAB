#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#define MAX 10
int A[MAX][MAX], B[MAX][MAX], sum[MAX][MAX], prod[MAX][MAX];
int N;
void* mat_add(void* arg) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            sum[i][j] = A[i][j] + B[i][j];
        }
    }
    pthread_exit(NULL);
}
void* mat_mul(void* arg) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            prod[i][j] = 0;
            for (int k = 0; k < N; k++) {
                prod[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    pthread_exit(NULL);
}

int main() {
    printf("-------------------------------------------------------------------------------\n");
    printf("Pthread to calculate addition and multiplication of matrix for Task Parallelism\n");
    printf("-------------------------------------------------------------------------------\n");
    pthread_t thread1, thread2;

    printf("Enter size of matrix (max %d): ", MAX);
    if (scanf("%d", &N) != 1 || N > MAX || N <= 0) {
        printf("Invalid input or size too large!\n");
        return 1;
    }
    while (getchar() != '\n'); 
    printf("Enter elements of Matrix A (%dx%d):\n", N, N);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            scanf("%d", &A[i][j]);
    printf("Enter elements of Matrix B (%dx%d):\n", N, N);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            scanf("%d", &B[i][j]);
    pthread_create(&thread1, NULL, mat_add, NULL);
    pthread_create(&thread2, NULL, mat_mul, NULL);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    printf("\n--- Results ---\n");
    printf("\nMatrix Addition (A + B):\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) printf("%d\t", sum[i][j]);
        printf("\n");
    }
    printf("\nMatrix Multiplication (A * B):\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) printf("%d\t", prod[i][j]);
        printf("\n");
    }
    return 0;
}

