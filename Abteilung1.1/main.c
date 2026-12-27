#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include "../Include/functions.h"


int main() {
    int size1 = 8;
    int size2 = 16;
    int size3 = 64;

    // Dynamically allocate memory for three arrays
    int *arr1 = malloc(size1 * sizeof(int));
    int *arr2 = malloc(size2 * sizeof(int));
    int *arr3 = malloc(size3 * sizeof(int));

    // Check if memory allocation was successful
    if (!arr1 || !arr2 || !arr3) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    srand(time(0));

    getArray(arr1, size1);
    getArray(arr2, size2);
    getArray(arr3, size3);

    char sortChoice;

    do {

        printf("Choose one of the following sorts:\n");
        printf("b - Bubble Sort\n");
        printf("i - Insertion Sort\n");
        printf("q - Quick Sort\n");
        printf("e - Exit\n");
        printf("Enter a selection: \n");
        /* On end of input scanf leaves sortChoice untouched, it never becomes 'e'
           and the menu repeats without end. */
        if (scanf(" %c", &sortChoice) != 1) {
            printf("\nInput ended.\n");
            break;
        }

        if (sortChoice == 'e') {
            break; // Exit the loop if 'e' is chosen
        }


        printf("Unsorted Array: \n");
        printArray(arr1, size1);
        printf("\n");
        printf("Unsorted Array:\n");
        printArray(arr2, size2);
        printf("\n");
        printf("Unsorted Array:\n");
        printArray(arr3, size3);
        printf("\n");

        // Perform the sorting based on user's choice
        switch (sortChoice) {
            case 'b':
                printf("You have choose Bubble Sort.\n");
                bubbleSort(arr1, size1, true);
                bubbleSort(arr2, size2, true);
                bubbleSort(arr3, size3, true);
                break;
            case 'i':
                printf("You have choose Insertion Sort.\n");
                insertionSort(arr1, size1, true);
                insertionSort(arr2, size2, true);
                insertionSort(arr3, size3, true);
                break;
            case 'q':
                printf("You have choose Quick Sort.\n");
                quickSort(arr1, 0, size1 - 1, true);
                quickSort(arr2, 0, size2 - 1, true);
                quickSort(arr3, 0, size3 - 1, true);
                break;
            default:
                printf("Invalid entry! Try again.\n");
                continue; // If the entry is invalid, continue to the next iteration of the loop
        }

        printf("Sorted Arrays:\n");

        printf("Array1: ");
        printArray(arr1, size1);
        check(arr1, size1, true);

        printf("\nArray2: ");
        printArray(arr2, size2);
        check(arr2, size2, true);

        printf("\nArray3: ");
        printArray(arr3, size3);
        check(arr3, size3, true);

        printf("\n");
    }while (sortChoice != 'e'); // Continue the loop until 'e' (exit) is chosen

    // Free the dynamically allocated memory to avoid memory leaks
    free(arr1);
    free(arr2);
    free(arr3);

    return 0;
}
