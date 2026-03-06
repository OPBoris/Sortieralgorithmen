#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../Include/functions.h"

// Define constants for string size and array size
#define STRING_SIZE 5
#define ARRAY_STRING 512

int main() {
    srand(time(NULL));

    // Declare an array of StringStruct to hold random strings
    StringStruct stringArray[ARRAY_STRING];

    // Generate random strings for each element in the stringArray
    for (int i = 0; i < ARRAY_STRING; i++) {
        random_string(stringArray[i].randomString, STRING_SIZE);
    }

    printf("Unsortiertes Array:\n");
    printStringArray(stringArray, ARRAY_STRING);

    // Aufsteigend sortieren
    clock_t begin = clock();
    quickSort_string(stringArray, 0, ARRAY_STRING - 1, 1);
    clock_t end = clock();
    double time_spent_string_up = (double)(end - begin) / CLOCKS_PER_SEC;

    printf("\nSortiertes Array aufsteigend:\n");
    printStringArray(stringArray, ARRAY_STRING);
    printf("\nLaufzeit aufsteigend: %.9f Sekunden\n", time_spent_string_up);

    // Absteigend sortieren
    begin = clock();
    quickSort_string(stringArray, 0, ARRAY_STRING - 1, 0);
    end = clock();
    double time_spent_string_down = (double)(end - begin) / CLOCKS_PER_SEC;

    printf("\nSortiertes Array absteigend:\n");
    printStringArray(stringArray, ARRAY_STRING);
    printf("\nLaufzeit absteigend: %.9f Sekunden\n", time_spent_string_down);

    return 0;
}
