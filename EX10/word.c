#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

#define QCAP 100
#define LINE_MAX_LEN 256

char qbuf[QCAP][LINE_MAX_LEN];
int q_head = 0, q_tail = 0, q_items = 0;

omp_lock_t qlock;

void queue_push(const char *s){
    omp_set_lock(&qlock);

    if(q_items < QCAP){
        strncpy(qbuf[q_tail], s, LINE_MAX_LEN - 1);
        qbuf[q_tail][LINE_MAX_LEN - 1] = '\0';
        q_tail = (q_tail + 1) % QCAP;
        q_items++;
    }

    omp_unset_lock(&qlock);
}

int queue_pop(char *out){
    int ok = 0;

    omp_set_lock(&qlock);

    if(q_items > 0){
        strncpy(out, qbuf[q_head], LINE_MAX_LEN);
        q_head = (q_head + 1) % QCAP;
        q_items--;
        ok = 1;
    }

    omp_unset_lock(&qlock);
    return ok;
}

void split_and_print(char *line){
    char *ctx = NULL;
    char *tok = strtok_r(line, " \t\n", &ctx);

    while(tok){
        #pragma omp critical
        {
            printf("Word: %s\n", tok);
        }
        tok = strtok_r(NULL, " \t\n", &ctx);
    }
}

int main(){
    omp_init_lock(&qlock);

    int producers = 2;
    int total_threads = 4;
    int finished = 0;

    #pragma omp parallel num_threads(total_threads)
    {
        int tid = omp_get_thread_num();

        if(tid < producers){
            char fname[32];
            snprintf(fname, sizeof(fname), "file%d.txt", tid);

            FILE *fp = fopen(fname, "r");
            if(!fp){
                #pragma omp critical
                printf("Error opening %s\n", fname);
            } else {
                char line[LINE_MAX_LEN];
                while(fgets(line, sizeof(line), fp)){
                    queue_push(line);
                }
                fclose(fp);
            }
        }

        #pragma omp barrier

        #pragma omp single
        finished = 1;

        if(tid >= producers){
            char line[LINE_MAX_LEN];

            for(;;){
                if(queue_pop(line)){
                    split_and_print(line);
                } else {
                    if(finished && q_items == 0)
                        break;
                }
            }
        }
    }

    omp_destroy_lock(&qlock);
    return 0;
}