#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>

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
    int i, j, k, sum, sid;
    double *max_shared;
    struct timespec start, end;

    // Shared memory for 4 processes
    sid = shmget(IPC_PRIVATE, 4 * sizeof(double), IPC_CREAT | 0777);
    max_shared = (double *)shmat(sid, 0, 0);

    printf("\nEnter matrixA size [m,n] : ");
    scanf("%d %d", &m1, &n1);
    printf("Enter matrixB size [m,n] : ");
    scanf("%d %d", &m2, &n2);

    if (!(m1 == m2 && n1 == n2) || !(m2 == n1) || !(m1 == n1)) {
        printf("Invalid sizes!\n");
        shmctl(sid, IPC_RMID, 0);
        return 0;
    }

    int **A = (int **)malloc(m1 * sizeof(int *));
    int **B = (int **)malloc(m2 * sizeof(int *));
    for (i = 0; i < m1; i++) A[i] = (int *)malloc(n1 * sizeof(int));
    for (i = 0; i < m2; i++) B[i] = (int *)malloc(n2 * sizeof(int));

    printf("\nEnter matrixA elements:\n");
    for (i = 0; i < m1; i++) for (j = 0; j < n1; j++) scanf("%d", &A[i][j]);
    printf("\nEnter matrixB elements:\n");
    for (i = 0; i < m2; i++) for (j = 0; j < n2; j++) scanf("%d", &B[i][j]);

    // PID 1: Addition
    if (fork() == 0) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        printf("\nAddition Result:\n");
        for (i = 0; i < m1; i++) {
            for (j = 0; j < n1; j++) printf("%d ", A[i][j] + B[i][j]);
            printf("\n");
        }
        clock_gettime(CLOCK_MONOTONIC, &end);
        max_shared[0] = ((end.tv_sec - start.tv_sec) * 1000.0) + ((end.tv_nsec - start.tv_nsec) / 1000000.0);
        exit(0);
    }

    // PID 2: Subtraction
    if (fork() == 0) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        printf("\nSubtraction Result:\n");
        for (i = 0; i < m1; i++) {
            for (j = 0; j < n1; j++) printf("%d ", A[i][j] - B[i][j]);
            printf("\n");
        }
        clock_gettime(CLOCK_MONOTONIC, &end);
        max_shared[1] = ((end.tv_sec - start.tv_sec) * 1000.0) + ((end.tv_nsec - start.tv_nsec) / 1000000.0);
        exit(0);
    }

    // PID 3: Multiplication
    if (fork() == 0) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        printf("\nMultiplication Result:\n");
        for (i = 0; i < m1; i++) {
            for (j = 0; j < m2; j++) {
                sum = 0;
                for (k = 0; k < n1; k++) sum += A[i][k] * B[k][j];
                printf("%d ", sum);
            }
            printf("\n");
        }
        clock_gettime(CLOCK_MONOTONIC, &end);
        max_shared[2] = ((end.tv_sec - start.tv_sec) * 1000.0) + ((end.tv_nsec - start.tv_nsec) / 1000000.0);
        exit(0);
    }

    // PID 4: Determinant
    if (fork() == 0) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        int detA = get_Det(A, m1);
        int detB = get_Det(B, m2);
        printf("\nDeterminant A: %d, Determinant B: %d\n", detA, detB);
        clock_gettime(CLOCK_MONOTONIC, &end);
        max_shared[3] = ((end.tv_sec - start.tv_sec) * 1000.0) + ((end.tv_nsec - start.tv_nsec) / 1000000.0);
        exit(0);
    }

    // Wait for all processes
    for (i = 0; i < 4; i++) wait(NULL);

    double max_time = 0;
    for (i = 0; i < 4; i++) {
        if (max_shared[i] > max_time) max_time = max_shared[i];
    }

    printf("\nParallel Execution Time (Max of all): %f ms\n", max_time);

    shmdt(max_shared);
    shmctl(sid, IPC_RMID, 0);
    return 0;
}

