#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../Include/functions.h"

int main(){
    int size = 32768;
    srand(time(0));
    double times[1][4];

    // Dynamically allocate memory for the original and copy arrays
    int *original = (int *)malloc(size * sizeof(int));
    int *copy = (int *)malloc(size * sizeof(int));

    // Check if memory allocation was successful
    if (original == NULL || copy == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    /* Filling "original". It used to fill a separate local array while the custom
       sort below was measured on "original", which was never written to - so the
       two algorithms were not sorting the same data, and one of them was sorting
       uninitialised memory. */
    getArray(original, size);

    // Variable to control whether the test is run again
    int runAgain = 1;

    // Start the loop for repeated tests
    while (runAgain) {
        // -------------------------------------------
        // Test custom quickSort (ascending and descending)
        // -------------------------------------------

        copyArray(original, copy, size);
        clock_t start = clock();
        quickSort(copy, 0, size - 1, true);
        clock_t end = clock();
        times[0][0] = ((double)(end - start)) / CLOCKS_PER_SEC;

        copyArray(original, copy, size);
        start = clock();
        quickSort(copy, 0, size - 1, false);
        end = clock();
        times[0][1] = ((double)(end - start)) / CLOCKS_PER_SEC;

        // -------------------------------------------
        // Test standard library qsort (ascending and descending)
        // -------------------------------------------

        copyArray(original, copy, size);
        start = clock();
        qsort(copy, size, sizeof(int), compareAscending);
        end = clock();
        times[0][2] = ((double)(end - start)) / CLOCKS_PER_SEC;

        copyArray(original, copy, size);
        start = clock();
        qsort(copy, size, sizeof(int), compareDescending);
        end = clock();
        times[0][3] = ((double)(end - start)) / CLOCKS_PER_SEC;

        printTable1(times, size);

        printf("\nDo you want to run test once again with the same array? (1 - Yes, 0 - No): ");
        if (scanf("%d", &runAgain) != 1) {
            printf("\nInput ended.\n");
            break;
        }
    }

    // Free dynamically allocated memory to avoid memory leaks
    free(original);
    free(copy);
    return 0;
}
