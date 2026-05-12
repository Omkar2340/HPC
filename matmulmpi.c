#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#define N 30
int main(int argc, char *argv[]) {
    int rank, size;
    int A[N][N];
    int B[N][N];
    int C1[N][N];   
    int C2[N][N];   
    double start, end;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if(rank == 0) {
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                A[i][j] = rand() % 10;
                B[i][j] = rand() % 10;
            }
        }
        printf("Matrix A:\n");
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                printf("%4d ", A[i][j]);
            }
            printf("\n");
        }
        printf("\nMatrix B:\n");
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                printf("%4d ", B[i][j]);
            }
            printf("\n");
        }
        start = MPI_Wtime();
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                C1[i][j] = 0;
                for(int k = 0; k < N; k++) {
                    C1[i][j] += A[i][k] * B[k][j];
                }
            }
        }
        end = MPI_Wtime();
        printf("\nSequential Result Matrix:\n");
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                printf("%4d ", C1[i][j]);
            }
            printf("\n");
        }
        printf("\nSequential Time = %f seconds\n",
               end - start);
    }
    int rows = N / size;
    int localA[rows][N];
    int localC[rows][N];
    MPI_Bcast(B, N * N, MPI_INT,0, MPI_COMM_WORLD);
    MPI_Scatter(A, rows * N, MPI_INT,localA, rows * N, MPI_INT,0, MPI_COMM_WORLD);
    start = MPI_Wtime();
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < N; j++) {
            localC[i][j] = 0;
            for(int k = 0; k < N; k++) {
                localC[i][j] +=localA[i][k] * B[k][j];
            }
        }
    }
    MPI_Gather(localC, rows * N, MPI_INT,C2, rows * N, MPI_INT,0, MPI_COMM_WORLD);
    end = MPI_Wtime();
    if(rank == 0) {
        printf("\nParallel Result Matrix:\n");
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                printf("%4d ", C2[i][j]);
            }
            printf("\n");
        }
        printf("\nParallel Time = %f seconds\n",
               end - start);
    }
    MPI_Finalize();
    return 0;
}


//mpicc matmulmpi.c -o matrix
//mpirun -np 4 ./matrix