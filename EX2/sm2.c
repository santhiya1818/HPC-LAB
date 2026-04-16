#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Recursive determinant function
int get_Det(int **mat, int n) {
    int det = 0;
    int i, j, x;
    if (n == 1) return mat[0][0];
    if (n == 2) return (mat[0][0] * mat[1][1]) - (mat[0][1] * mat[1][0]);

    int **temp = (int **)malloc(n * sizeof(int *));
    for (i = 0; i < n; i++) temp[i] = (int *)malloc(n * sizeof(int));

    for (x = 0; x < n; x++) {
        int subi = 0;
        for (i = 1; i < n; i++) {
            int subj = 0;
            for (j = 0; j < n; j++) {
                if (j == x) continue;
                temp[subi][subj] = mat[i][j];
                subj++;
            }
            subi++;
        }
        int sign = (x % 2 == 0) ? 1 : -1;
        det += sign * mat[0][x] * get_Det(temp, n - 1);
    }
    
    for(i = 0; i < n; i++) free(temp[i]);
    free(temp);
    return det;
}

int main() {
    int m1, n1, m2, n2;
    int i, j, k, sum;
    struct timespec start, end;

    printf("\nEnter matrixA size [m,n] : ");
    if(scanf("%d %d", &m1, &n1) != 2) return 1;
    printf("Enter matrixB size [m,n] : ");
    if(scanf("%d %d", &m2, &n2) != 2) return 1;

    if (!(m1 == m2 && n1 == n2) || !(m2 == n1) || !(m1 == n1)) {
        printf("Matrix sizes are invalid for the requested operations!\n");
        return 0;
    }

    int **A = (int **)malloc(m1 * sizeof(int *));
    int **B = (int **)malloc(m2 * sizeof(int *));
    int **C = (int **)malloc(m1 * sizeof(int *));
    for (i = 0; i < m1; i++) A[i] = (int *)malloc(n1 * sizeof(int));
    for (i = 0; i < m2; i++) B[i] = (int *)malloc(n2 * sizeof(int));
    for (i = 0; i < m1; i++) C[i] = (int *)malloc(n2 * sizeof(int));

    printf("\nEnter matrixA:\n");
    for (i = 0; i < m1; i++) for (j = 0; j < n1; j++) scanf("%d", &A[i][j]);
    printf("\nEnter matrixB:\n");
    for (i = 0; i < m2; i++) for (j = 0; j < n2; j++) scanf("%d", &B[i][j]);

    // --- START SERIAL EXECUTION TIMING ---
    clock_gettime(CLOCK_MONOTONIC, &start);

    printf("\nAddition Result:\n");
    for (i = 0; i < m1; i++) {
        for (j = 0; j < n1; j++) printf("%d ", A[i][j] + B[i][j]);
        printf("\n");
    }

    printf("\nSubtraction Result:\n");
    for (i = 0; i < m1; i++) {
        for (j = 0; j < n1; j++) printf("%d ", A[i][j] - B[i][j]);
        printf("\n");
    }

    printf("\nMultiplication Result:\n");
    for (i = 0; i < m1; i++) {
        for (j = 0; j < m2; j++) {
            sum = 0;
            for (k = 0; k < n1; k++) sum += A[i][k] * B[k][j];
            printf("%d ", sum);
        }
        printf("\n");
    }

    printf("\nDeterminant A: %d", get_Det(A, m1));
    printf("\nDeterminant B: %d\n", get_Det(B, m2));

    clock_gettime(CLOCK_MONOTONIC, &end);
    // --- END SERIAL EXECUTION TIMING ---

    // Final Calculation in Milliseconds
    double time_taken = (end.tv_sec - start.tv_sec) * 1000.0;
    time_taken += (end.tv_nsec - start.tv_nsec) / 1000000.0;

    printf("\nTotal Serial Time taken : %f ms\n\n", time_taken);

    for(i = 0; i < m1; i++) { free(A[i]); free(B[i]); free(C[i]); }
    free(A); free(B); free(C);

    return 0;
}


