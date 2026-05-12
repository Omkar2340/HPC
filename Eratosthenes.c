#include <stdio.h>
#include <math.h>
#include <mpi.h>
#define MAX 100
int main(int argc, char *argv[]) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int chunk = MAX / size;
    int start = rank * chunk + 2;
    int end = start + chunk - 1;
    if(rank == size - 1) {
        end = MAX;
    }
    printf("\nProcess %d primes:\n", rank);
    for(int num = start; num <= end; num++) {
        int prime = 1;
        for(int i = 2; i <= sqrt(num); i++) {
            if(num % i == 0) {
                prime = 0;
                break;
            }
        }
        if(prime && num > 1) {
            printf("%d ", num);
        }
    }
    printf("\n");
    MPI_Barrier(MPI_COMM_WORLD);
    if(rank == 0) {
        printf("\nFinal Combined Prime Numbers:\n");
        for(int num = 2; num <= MAX; num++) {
            int prime = 1;
            for(int i = 2; i <= sqrt(num); i++) {
                if(num % i == 0) {
                    prime = 0;
                    break;
                }
            }
            if(prime) {
                printf("%d ", num);
            }
        }
        printf("\n");
    }
    MPI_Finalize();
    return 0;
}

//mpicc sieve.c -o sieve -lm
//mpirun -np 4 ./sieve