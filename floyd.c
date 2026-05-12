#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>
#define N 4
#define INF 999
int main(int argc, char *argv[]) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int graph[N][N];
    srand(time(0));
    if(rank == 0) {
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                if(i == j) {
                    graph[i][j] = 0;
                }
                else {
                    graph[i][j] =
                    rand() % 20 + 1;
                }
            }
        }
        printf("Initial Matrix:\n");
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                printf("%3d ",graph[i][j]);
            }
            printf("\n");
        }
        printf("\n");
    }
    int rows = N / size;
    int local[rows][N];
    MPI_Scatter(graph,rows * N,MPI_INT,local,rows * N,MPI_INT,0,MPI_COMM_WORLD);
    int row[N];
    for(int k = 0; k < N; k++) {
        int owner = k / rows;
        if(rank == owner) {
            for(int j = 0; j < N; j++) {
                row[j] = local[k % rows][j];
            }
        }
        MPI_Bcast(row,N,MPI_INT,owner,MPI_COMM_WORLD);
        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < N; j++) {
                if(local[i][k] + row[j]< local[i][j]) {
                    local[i][j] =local[i][k] + row[j];
                }
            }
        }
    }
    MPI_Gather(local,rows * N,MPI_INT,graph,rows * N,MPI_INT,0,MPI_COMM_WORLD);
    if(rank == 0) {
        printf("Shortest Path Matrix:\n");
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                printf("%3d ",graph[i][j]);
            }
            printf("\n");
        }
    }
    MPI_Finalize();
    return 0;
}

//mpicc floyd.c -o floyd
//mpirun -np 2 ./floyd