#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int m, n, i, j, k;

    printf("Enter number of rows and columns: ");
    scanf("%d %d", &m, &n);

    int **A = malloc(m * sizeof(int *));
    int **B = malloc(m * sizeof(int *));
    int **C = malloc(m * sizeof(int *));

    for (i = 0; i < m; i++) {
        A[i] = malloc(n * sizeof(int));
        B[i] = malloc(n * sizeof(int));
        C[i] = malloc(n * sizeof(int));
    }

    printf("\nEnter Matrix A:\n");
    for(i=0;i<m;i++)
        for(j=0;j<n;j++)
            scanf("%d",&A[i][j]);

    printf("\nEnter Matrix B:\n");
    for(i=0;i<m;i++)
        for(j=0;j<n;j++)
            scanf("%d",&B[i][j]);

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);


    for(i=0;i<m;i++){
        for(j=0;j<n;j++){
            C[i][j] = 0;
            for(k=0;k<n;k++){
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double time_taken = (end.tv_sec - start.tv_sec)
                      + (end.tv_nsec - start.tv_nsec)/1e9;

    printf("\nResult Matrix (Serial):\n");
    for(i=0;i<m;i++){
        for(j=0;j<n;j++)
            printf("%5d ",C[i][j]);
        printf("\n");
    }

    printf("\nSerial Execution Time = %.9f seconds\n", time_taken);

    for (i = 0; i < m; i++) {
        free(A[i]); free(B[i]); free(C[i]);
    }
    free(A); free(B); free(C);
}


