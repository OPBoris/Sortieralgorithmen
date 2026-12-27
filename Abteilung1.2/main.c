#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "../Include/functions.h"

// Define the number of different array sizes to be tested
#define NUM_SIZES 7

int main(void) {
    int sizes[NUM_SIZES] = {8, 32, 128, 512, 2048, 8192, 32768};
    double times[NUM_SIZES][3][6]; // A 3D array to store execution times for different algorithms and cases

    // Loop through all array sizes
    for (int i = 0; i < NUM_SIZES; i++) {
        int size = sizes[i];

        // Dynamically allocate memory for the original and copy arrays
        int *original = (int *)malloc(size * sizeof(int));
        int *copy = (int *)malloc(size * sizeof(int));

        if (original == NULL || copy == NULL) {
            fprintf(stderr, "Error: Memory allocation failed.\n");
            return 1;
        }
        srand(time(0));

        // Generate a randomized array for testing
        getArray(original, size);

        // BubbleSort
        copyArray(original, copy, size);
        clock_t start = clock();
        bubbleSort(copy, size, true);
        clock_t end = clock();
        times[i][0][0] = ((double)(end - start)) / CLOCKS_PER_SEC;
        /* The ascending run above left "copy" sorted. Without restoring it the
           descending measurement would time a sorted input, not the one the table
           is labelled with. */
        copyArray(original, copy, size);
        start = clock();
        bubbleSort(copy, size, false);
        end = clock();
        times[i][0][1] = ((double)(end - start)) / CLOCKS_PER_SEC;

        // QuickSort
        copyArray(original, copy, size);
        start = clock();
        quickSort(copy, 0, size - 1, true);
        end = clock();
        times[i][0][2] = ((double)(end - start)) / CLOCKS_PER_SEC;
        /* The ascending run above left "copy" sorted. Without restoring it the
           descending measurement would time a sorted input, not the one the table
           is labelled with. */
        copyArray(original, copy, size);
        start = clock();
        quickSort(copy, 0, size - 1, false);
        end = clock();
        times[i][0][3] = ((double)(end - start)) / CLOCKS_PER_SEC;

        // InsertionSort
        copyArray(original, copy, size);
        start = clock();
        insertionSort(copy, size, true);
        end = clock();
        times[i][0][4] = ((double)(end - start)) / CLOCKS_PER_SEC;
        /* The ascending run above left "copy" sorted. Without restoring it the
           descending measurement would time a sorted input, not the one the table
           is labelled with. */
        copyArray(original, copy, size);
        start = clock();
        insertionSort(copy, size, false);
        end = clock();
        times[i][0][5] = ((double)(end - start)) / CLOCKS_PER_SEC;

        // Generate an ascending array for testing
        getAscendingArray(original, size);

        // BubbleSort
        copyArray(original, copy, size);
        start = clock();
        bubbleSort(copy, size, true);
        end = clock();
        times[i][1][0] = ((double)(end - start)) / CLOCKS_PER_SEC;
        /* The ascending run above left "copy" sorted. Without restoring it the
           descending measurement would time a sorted input, not the one the table
           is labelled with. */
        copyArray(original, copy, size);
        start = clock();
        bubbleSort(copy, size, false);
        end = clock();
        times[i][1][1] = ((double)(end - start)) / CLOCKS_PER_SEC;

        // QuickSort
        copyArray(original, copy, size);
        start = clock();
        quickSort(copy, 0, size - 1, true);
        end = clock();
        times[i][1][2] = ((double)(end - start)) / CLOCKS_PER_SEC;
        /* The ascending run above left "copy" sorted. Without restoring it the
           descending measurement would time a sorted input, not the one the table
           is labelled with. */
        copyArray(original, copy, size);
        start = clock();
        quickSort(copy, 0, size - 1, false);
        end = clock();
        times[i][1][3] = ((double)(end - start)) / CLOCKS_PER_SEC;

        // InsertionSort
        copyArray(original, copy, size);
        start = clock();
        insertionSort(copy, size, true);
        end = clock();
        times[i][1][4] = ((double)(end - start)) / CLOCKS_PER_SEC;
        /* The ascending run above left "copy" sorted. Without restoring it the
           descending measurement would time a sorted input, not the one the table
           is labelled with. */
        copyArray(original, copy, size);
        start = clock();
        insertionSort(copy, size, false);
        end = clock();
        times[i][1][5] = ((double)(end - start)) / CLOCKS_PER_SEC;

        // Generate a descending array for testing
        getDescendingArray(original, size);

        // BubbleSort
        copyArray(original, copy, size);
        start = clock();
        bubbleSort(copy, size, true);
        end = clock();
        times[i][2][0] = ((double)(end - start)) / CLOCKS_PER_SEC;
        /* The ascending run above left "copy" sorted. Without restoring it the
           descending measurement would time a sorted input, not the one the table
           is labelled with. */
        copyArray(original, copy, size);
        start = clock();
        bubbleSort(copy, size, false);
        end = clock();
        times[i][2][1] = ((double)(end - start)) / CLOCKS_PER_SEC;

        // QuickSort
        copyArray(original, copy, size);
        start = clock();
        quickSort(copy, 0, size - 1, true);
        end = clock();
        times[i][2][2] = ((double)(end - start)) / CLOCKS_PER_SEC;
        /* The ascending run above left "copy" sorted. Without restoring it the
           descending measurement would time a sorted input, not the one the table
           is labelled with. */
        copyArray(original, copy, size);
        start = clock();
        quickSort(copy, 0, size - 1, false);
        end = clock();
        times[i][2][3] = ((double)(end - start)) / CLOCKS_PER_SEC;

        // InsertionSort
        copyArray(original, copy, size);
        start = clock();
        insertionSort(copy, size, true);
        end = clock();
        times[i][2][4] = ((double)(end - start)) / CLOCKS_PER_SEC;
        /* The ascending run above left "copy" sorted. Without restoring it the
           descending measurement would time a sorted input, not the one the table
           is labelled with. */
        copyArray(original, copy, size);
        start = clock();
        insertionSort(copy, size, false);
        end = clock();
        times[i][2][5] = ((double)(end - start)) / CLOCKS_PER_SEC;

        // Free allocated memory for the original and copy arrays
        free(original);
        free(copy);
    }


    printTable(times, sizes, NUM_SIZES, 0);
    printTable(times, sizes, NUM_SIZES, 1);
    printTable(times, sizes, NUM_SIZES, 2);

    return 0;
}
