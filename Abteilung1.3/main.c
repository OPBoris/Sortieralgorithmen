#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../Include/functions.h"

// Define the number of iterations (runs)
#define RUNTIME 20

int main() {

    int size = 2048;

    //Allocate memory for the original and array to be sored and runtime
    int* originalArray = (int*)malloc(size * sizeof(int));
    int* adaptivArray = (int*)malloc(size * sizeof(int));
    double* time_spent = (double*)malloc(RUNTIME * sizeof(double));

    if (originalArray == NULL || adaptivArray == NULL || time_spent == NULL) {
        printf("Failed memory allocation!\n");
        return 1;
    }

    srand(time(NULL));

    getArray(originalArray, size);

    // Uncomment the line 28 if you want to print the array
    //printArray(originalArray, size);

    // Loop to run the sorting algorithm multiple times (RUNTIME iterations)
    for (int i = 0; i < RUNTIME; i++) {
        // Copy the contents of originalArray to adaptivArray before each run
        for (int j = 0; j < size; j++) {
            adaptivArray[j] = originalArray[j];
        }

        clock_t begin = clock();
        bubbleSort(adaptivArray, size, true);
        clock_t end = clock();
        time_spent[i] = (double)(end - begin) / CLOCKS_PER_SEC;
    }

    // Initialize variables to store the minimum, maximum, and total time
    double minTime = time_spent[0];
    double maxTime = time_spent[0];
    double totalTime = 0.0;

    // Loop through all recorded times to calculate min, max, and total time
    for (int i = 0; i < RUNTIME; i++) {
        if (time_spent[i] < minTime){
            minTime = time_spent[i]; // Update min time if a lower value is found
        }

        if (time_spent[i] > maxTime){
            maxTime = time_spent[i]; // Update max time if a higher value is found
        }
        totalTime += time_spent[i]; // Accumulate total time for average calculation
    }

    double avgTime = totalTime / RUNTIME;

    printf("\n");
    printf("Anzahl der Durchläufe %d \n", RUNTIME);
    printf("Laufzeiten in Sekunden\n");

    // Loop to print each run's time
    for (int i = 0; i < RUNTIME; i++) {
        printf("Durchlauf %2d: %.6fs \n", i + 1, time_spent[i]);
    }

    printf("Mindeste Durchlaufszeit:  %.6fs \n", minTime);
    printf("\n");
    printf("Maximalste Durchlaufszeit:  %.6fs \n", maxTime);
    printf("\n");
    printf("Durchschnittliche Laufzeit:  %.6fs \n", avgTime);
    printf("\n");

    // Free the dynamically allocated memory
    free(originalArray);
    free(adaptivArray);
    free(time_spent);

    return 0;
}
