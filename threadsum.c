#include <stdio.h>
#include <omp.h>
int main() {
    int sum = 0;
    #pragma omp parallel
    {
        int id = omp_get_thread_num();
        int square = id * id;
        printf("Thread ID = %d , Square = %d\n",id, square);
        #pragma omp atomic
        sum += square;
    }
    printf("\nSum of Squares = %d\n", sum);
    return 0;
}

//gcc threadsum.c -fopenmp -o square
// ./square