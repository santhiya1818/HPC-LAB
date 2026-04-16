#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char* argv[]) {
    int rank, size;
    int n;
    int search_num;
    int *array = NULL;
    int local_count = 0, total_count = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
	printf("Enter no of nos:");
	fflush(stdout);
	scanf("%d",&n);
	int *sendcounts = malloc(size * sizeof(int));
        int *displs = malloc(size * sizeof(int));


        array = (int *)malloc(n * sizeof(int));
        printf("Enter number to search for: ");
        fflush(stdout);
        scanf("%d", &search_num);

        srand(time(NULL));
        printf("Full Array: ");
        for (int i = 0; i < n; i++) {
            array[i] = rand() % 10;
            printf("%d ", array[i]);
        }
        printf("\n\n");
    }


    MPI_Bcast(&search_num, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    int *sendcounts = malloc(size * sizeof(int));
        int *displs = malloc(size * sizeof(int));

        int rem = n % size;
        int sum = 0;
        for (int i = 0; i < size; i++) {
                sendcounts[i] = (n / size) + (i < rem ? 1 : 0);
                displs[i] = sum;
                sum += sendcounts[i];
        }

        int local_n = sendcounts[rank];
        int *sub_array = (int *)malloc(local_n * sizeof(int));


    MPI_Scatterv(array, sendcounts, displs, MPI_INT,
                 sub_array, local_n, MPI_INT,
                 0, MPI_COMM_WORLD);

    for (int p = 0; p < size; p++) {
        if (rank == p) {
            printf("Process %d received (%d elements): ", rank, local_n);
            for (int i = 0; i < local_n; i++) printf("%d ", sub_array[i]);
            printf("\n");
            fflush(stdout);
        }
        MPI_Barrier(MPI_COMM_WORLD);
    }

    for (int i = 0; i < local_n; i++) {
        if (sub_array[i] == search_num) local_count++;
    }

    MPI_Reduce(&local_count, &total_count, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("\nTotal frequency of %d = %d\n", search_num, total_count);
        free(array);
    }

    free(sub_array);
    free(sendcounts);
    free(displs);
    MPI_Finalize();
    return 0;
}

