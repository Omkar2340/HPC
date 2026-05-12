#include <stdio.h>
#include <omp.h>
#include <stdlib.h>
#define N 20

int main() {
    int A[N][N];
    int B[N][N];
    int C1[N][N];
    int C2[N][N];
    double start, end;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            A[i][j] =rand()%100;
            B[i][j] = rand()%100;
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
    start = omp_get_wtime();
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            C1[i][j] = 0;
            for(int k = 0; k < N; k++) {
                C1[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    end = omp_get_wtime();
    printf("\nSequential Result Matrix:\n");
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            printf("%4d ", C1[i][j]);
        }
        printf("\n");
    }
    printf("\nSequential Time = %f seconds\n", end - start);
    start = omp_get_wtime();
    #pragma omp parallel for
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            C2[i][j] = 0;
            for(int k = 0; k < N; k++) {
                C2[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    end = omp_get_wtime();
    printf("\nParallel Result Matrix:\n");
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            printf("%4d ", C2[i][j]);
        }
        printf("\n");
    }
    printf("\nParallel Time = %f seconds\n", end - start);
    return 0;
}


// gcc -fopenmp -o matmul matMultiopen.c
// ./matmul
