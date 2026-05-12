#include <stdio.h>
#include <math.h>
#include <time.h>
int main() {
    int n;
    printf("Enter number of Boolean variables: ");
    scanf("%d", &n);
    long long total = pow(2, n);
    long long count = 0;
    clock_t start, end;
    start = clock();
    for(long long i = 0; i < total; i++) {
        int result = 0;
        for(int j = 0; j < n; j++) {
            int bit = (i >> j) & 1;
            result = result || bit;
        }
        if(result) {
            count++;
        }
    }
    end = clock();
    double time_taken;
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("\nTotal Combinations = %lld\n", total);
    printf("Satisfied Inputs = %lld\n", count);
    printf("Execution Time = %f seconds\n", time_taken);
    return 0;
}

//gcc booleanSAT.c -o circuit -lm
// ./circuit