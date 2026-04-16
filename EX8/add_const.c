#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 1000000

int main() {
   int K;
    int *a = (int*)malloc(N * sizeof(int));
    int *result = (int*)malloc(N * sizeof(int));
    for (int i = 0; i < N; i++) {
        a[i] = i; 
    }
    printf("Adding constant K to array...\n");
    printf("Enter the costant:");
    scanf("%d",&K);
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        result[i] = a[i] + K;
    }
    printf("Results:\n");
    for (int i = 0; i < 5; i++) {
        printf("%d + %d = %d\n", a[i], K, result[i]);
    }
    printf("...\n");
    printf("%d + %d = %d\n", a[N-1], K, result[N-1]);
    free(a);
    free(result);
    return 0;
}

