#include<stdio.h>
#include<stdlib.h>
#include<omp.h>

#define QSIZE 100
#define MAX 50

int buffer[QSIZE][MAX];
int len[QSIZE];

int head = 0, tail = 0, items = 0;
omp_lock_t qlock;

int finished = 0;

void push(int *a, int n){
    omp_set_lock(&qlock);

    for(int i = 0; i < n; i++)
        buffer[tail][i] = a[i];

    len[tail] = n;
    tail = (tail + 1) % QSIZE;
    items++;

    omp_unset_lock(&qlock);
}

int pop(int *a, int *n){
    int flag = 0;

    omp_set_lock(&qlock);

    if(items > 0){
        *n = len[head];

        for(int i = 0; i < *n; i++)
            a[i] = buffer[head][i];

        head = (head + 1) % QSIZE;
        items--;

        flag = 1;
    }

    omp_unset_lock(&qlock);
    return flag;
}

int calcMean(int *a, int n){
    int total = 0;
    for(int i = 0; i < n; i++)
        total += a[i];

    return total / n;
}

int calcVar(int *a, int n){
    int total = 0, sq = 0;

    for(int i = 0; i < n; i++)
        total += a[i];

    int avg = total / n;

    for(int i = 0; i < n; i++)
        sq += (a[i] - avg) * (a[i] - avg);

    return sq / n;
}

int main(){
    omp_init_lock(&qlock);

    int total_mean = 0, total_var = 0;

    #pragma omp parallel num_threads(5)
    {
        int tid = omp_get_thread_num();

        if(tid == 0){
            int k;
            printf("Enter the no of array:");
            scanf("%d", &k);

            for(int i = 0; i < k; i++){
                int n;
                scanf("%d", &n);

                int *temp = (int*)malloc(n * sizeof(int));

                for(int j = 0; j < n; j++)
                {
                    printf("Enter array %d with size and elements:",j+1);
                    scanf("%d", &temp[j]);
                }

                push(temp, n);
                free(temp);
            }

            finished = 1;
        }

        else{
            int temp[MAX], n;

            while(1){
                if(pop(temp, &n)){
                    int m = calcMean(temp, n);
                    int v = calcVar(temp, n);

                    #pragma omp critical
                    {
                        total_mean += m;
                        total_var += v;
                    }
                }
                else{
                    if(finished) break;
                }
            }
        }
    }

    printf("GLOBAL MEAN = %d\n", total_mean);
    printf("GLOBAL VARIANCE = %d\n", total_var);

    omp_destroy_lock(&qlock);
    return 0;
}