#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../Include/functions.h"

int main() {
    int size = 2048;
    int arr[size];

    // Measure the time for array initialization and sorting
    clock_t start = clock();
    getArray(arr, size); // Initialize array with random values
    clock_t end = clock();
    double initializationTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Unsorted array:\n");
    printArray(arr, size);
    printf("\nInitialization time for array: %.6f seconds\n", initializationTime);

    // Sort the array and measuring time
    start = clock();
    insertionSort(arr, size, true);
    end = clock();
    double arraySortTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nSorted array:\n");
    printArray(arr, size);
    printf("\nSorting time for array: %.6f seconds\n", arraySortTime);

    // Measure the time for list initialization and sorting
    start = clock();
    Node *listHead = NULL;
    generateRandomNumbers(arr, &listHead, size); // Initialize the linked list with random values
    end = clock();
    initializationTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nUnsorted list:\n");
    printList(listHead);
    printf("\nInitialization time for list: %.6f seconds\n", initializationTime);

    // Sorting list and measuring time
    start = clock();
    insertionSortList(&listHead);
    end = clock();
    double listSortTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nSorted list:\n");
    printList(listHead);
    printf("\nSorting time for list: %.6f seconds\n", listSortTime);

    // Print a comparison table
    printTable2(initializationTime, arraySortTime, listSortTime);

    // Free the memory allocated for the list
    freeList(listHead);

    return 0;
}
