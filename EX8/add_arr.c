#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 100000

int main() {
    int *a = (int*)malloc(N * sizeof(int));
    int *b = (int*)malloc(N * sizeof(int));
    int *c = (int*)malloc(N * sizeof(int));
    for (int i = 0; i < N; i++) {
        a[i] = i;       
        b[i] = i * 2;   
    }
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        c[i] = a[i] + b[i];
    }
    printf("Parallel Addition Results:\n");
    
    for (int i = 0; i < 5; i++) {
        printf("%d + %d = %d\n", a[i], b[i], c[i]);
    }
    printf("...\n");
    printf("%d + %d = %d\n", a[N-1], b[N-1], c[N-1]);
    free(a);
    free(b);
    free(c);

    return 0;
}

