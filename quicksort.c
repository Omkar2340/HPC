#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#define SIZE 10000
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for(int j = low; j < high; j++) {
        if(arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}
void sequential_quicksort(int arr[], int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        sequential_quicksort(arr, low, pi - 1);
        sequential_quicksort(arr, pi + 1, high);
    }
}
void parallel_quicksort(int arr[], int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        #pragma omp task
        parallel_quicksort(arr, low, pi - 1);
        #pragma omp task
        parallel_quicksort(arr, pi + 1, high);
    }
}
int main() {
    int arr1[SIZE];
    int arr2[SIZE];
    double start, end;
    for(int i = 0; i < SIZE; i++) {
        arr1[i] = rand() % 100;
        arr2[i] = arr1[i];
    }
    printf("Original Array:\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr1[i]);
    }
    printf("\n");
    start = omp_get_wtime();
    sequential_quicksort(arr1, 0, SIZE - 1);
    end = omp_get_wtime();
    printf("\nSequential Sorted Array:\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr1[i]);
    }
    printf("\nSequential Time = %f seconds\n", end - start);
    start = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp single
        parallel_quicksort(arr2, 0, SIZE - 1);
    }
    end = omp_get_wtime();
    printf("\nParallel Sorted Array:\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr2[i]);
    }
    printf("\nParallel Time = %f seconds\n", end - start);
    return 0;
}

//gcc quicksort.c -fopenmp -o quicksort
// ./quicksort