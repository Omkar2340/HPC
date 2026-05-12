// Matrix Multiplication using OpenMP embedded in MPI

#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <omp.h>

#define N 4

int main(int argc, char *argv[]) {

    int rank, size;

    int A[N][N];
    int B[N][N];
    int C[N][N];

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int rows = N / size;

    int localA[rows][N];

    int localC[rows][N];

    double start, end;

    // -----------------------------
    // Master Initializes Matrices
    // -----------------------------

    if(rank == 0) {

        for(int i = 0; i < N; i++) {

            for(int j = 0; j < N; j++) {

                A[i][j] = rand() % 10;

                B[i][j] = rand() % 10;
            }
        }

        // Print Matrix A
        printf("Matrix A:\n");

        for(int i = 0; i < N; i++) {

            for(int j = 0; j < N; j++) {

                printf("%4d ", A[i][j]);
            }

            printf("\n");
        }

        // Print Matrix B
        printf("\nMatrix B:\n");

        for(int i = 0; i < N; i++) {

            for(int j = 0; j < N; j++) {

                printf("%4d ", B[i][j]);
            }

            printf("\n");
        }
    }

    // -----------------------------
    // Broadcast Matrix B
    // -----------------------------

    MPI_Bcast(B,
              N * N,
              MPI_INT,
              0,
              MPI_COMM_WORLD);

    // -----------------------------
    // Scatter Rows of Matrix A
    // -----------------------------

    MPI_Scatter(A,
                rows * N,
                MPI_INT,

                localA,
                rows * N,
                MPI_INT,

                0,
                MPI_COMM_WORLD);

    start = MPI_Wtime();

    // -----------------------------
    // OpenMP Parallel Multiplication
    // -----------------------------

    #pragma omp parallel for collapse(2)

    for(int i = 0; i < rows; i++) {

        for(int j = 0; j < N; j++) {

            localC[i][j] = 0;

            for(int k = 0; k < N; k++) {

                localC[i][j] +=
                localA[i][k] * B[k][j];
            }
        }
    }

    // -----------------------------
    // Gather Final Result
    // -----------------------------

    MPI_Gather(localC,
               rows * N,
               MPI_INT,

               C,
               rows * N,
               MPI_INT,

               0,
               MPI_COMM_WORLD);

    end = MPI_Wtime();

    // -----------------------------
    // Master Prints Result
    // -----------------------------

    if(rank == 0) {

        printf("\nResult Matrix:\n");

        for(int i = 0; i < N; i++) {

            for(int j = 0; j < N; j++) {

                printf("%4d ", C[i][j]);
            }

            printf("\n");
        }

        printf("\nExecution Time = %f seconds\n",
               end - start);
    }

    MPI_Finalize();

    return 0;
}
