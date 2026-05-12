#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    const int N_per_proc = 4;
    const int total_N = N_per_proc * size;
    int *global_array = NULL;
    int local_data[N_per_proc];
    int original_local[N_per_proc];
    if(rank == 0) {
        global_array =(int*)malloc(total_N * sizeof(int));
        printf("INPUT ARRAY\n");
        for(int i = 0; i < total_N; i++) {
            global_array[i] = i + 1;
            printf("%d ", global_array[i]);
        }
        printf("\n\nPROCESSING WORKFLOW\n");
    }
    MPI_Scatter(global_array,N_per_proc,MPI_INT,local_data,N_per_proc,MPI_INT,0,MPI_COMM_WORLD);
    for(int i = 0; i < N_per_proc; i++) {
        original_local[i] = local_data[i];
    }
    for(int i = 1; i < N_per_proc; i++) {
        local_data[i] += local_data[i - 1];
    }
    int local_total =local_data[N_per_proc - 1];
    int offset = 0;
    MPI_Exscan(&local_total,&offset,1,MPI_INT,MPI_SUM,MPI_COMM_WORLD);
    if(rank > 0) {
        for(int i = 0; i < N_per_proc; i++) {
            local_data[i] += offset;
        }
    }
    for(int i = 0; i < size; i++) {
        if(rank == i) {
            printf("[Rank %d] Logic: { ",rank);
            for(int j = 0; j < N_per_proc; j++) {
                printf("%d ",
                       original_local[j]);
            }
            printf("} -> LocalSum: %d | Offset: %d\n",local_total,offset);
            fflush(stdout);
        }
        MPI_Barrier(MPI_COMM_WORLD);
    }
    int *final_array = NULL;
    if(rank == 0) {
        final_array =(int*)malloc(total_N * sizeof(int));
    }
    MPI_Gather(local_data,N_per_proc,MPI_INT,final_array,N_per_proc,MPI_INT,0,MPI_COMM_WORLD);
    if(rank == 0) {
        printf("\nPREFIX SUM\n");
        for(int i = 0; i < total_N; i++) {
            printf("%d ",final_array[i]);
        }
        printf("\n");
        free(global_array);
        free(final_array);
    }
    MPI_Finalize();
    return 0;
}

//mpicc prefix.c -o prefix
//mpirun -np 4 ./prefix