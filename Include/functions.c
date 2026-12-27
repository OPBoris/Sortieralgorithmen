#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include "functions.h"


/**
 * @brief Swaps the values of two integers.
 *
 * @param a Pointer to the first integer.
 * @param b Pointer to the second integer.
 */
void sort(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * @brief Sorts an array using the Bubble Sort algorithm.
 *
 * @param arr Array to be sorted.
 * @param size Number of elements in the array.
 * @param ascending Sort order: true for ascending, false for descending.
 */
void bubbleSort(int arr[], int size, bool ascending) {
    for (int i = 0; i < size - 1; i++) {
        bool swapped = false; ///< Flag to track if any elements were swapped during this pass
        for (int j = 0; j < size - i - 1; j++) {
            if ((ascending && arr[j] > arr[j + 1]) || (!ascending && arr[j] < arr[j + 1])) {
                sort(&arr[j], &arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

/**
 * @brief Sorts an array using the Insertion Sort algorithm.
 *
 * @param arr Array to be sorted.
 * @param size Number of elements in the array.
 * @param ascending Sort order: true for ascending, false for descending.
 */
void insertionSort(int arr[], int size, bool ascending) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;

        ///<  Shift elements of the sorted portion of the array
        ///<  to the right until the correct position for the "key" is found
        while ((j >= 0) && ((ascending && arr[j] > key) || (!ascending && arr[j] < key))) {
            arr[j + 1] = arr[j];
            j--;
        }

        ///< Place the "key" in its correct position
        arr[j + 1] = key;
    }
}

/**
 * @brief Partitions an array for the Quick Sort algorithm.
 *
 * @param arr Array to be partitioned.
 * @param low Starting index of the partition.
 * @param high Ending index of the partition.
 * @param ascending Sort order: true for ascending, false for descending.
 * @return The partition(pivot) index.
 */
int partition(int arr[], int low, int high, bool ascending) {
    ///< If the range is invalid, return the lower bound
    if (low > high){
        return low;
    }
    ///< Set the last element as the pivot
    int pivot = arr[high];
    int i = low - 1;

    ///< Traverse the array from the low index to one before the high index
    for (int j = low; j < high; j++) {
        if ((ascending && arr[j] < pivot) || (!ascending && arr[j] > pivot)) {
            i++;
            sort(&arr[i], &arr[j]);
        }
    }
    sort(&arr[i + 1], &arr[high]);
    return i + 1;
}

/**
 * @brief Sorts an array using the Quick Sort algorithm (iterative).
 *
 * @param arr Array to be sorted.
 * @param low Starting index of the array.
 * @param high Ending index of the array.
 * @param ascending Sort order: true for ascending, false for descending.
 */
void quickSort(int arr[], int low, int high, bool ascending) {
    ///< Nothing to sort. Without this the allocation below is zero bytes and the two
    ///< pushes that follow write past the end of it.
    if (low >= high) {
        return;
    }

    int* stack = (int*)malloc((size_t)(high - low + 1) * sizeof(int));
    if (stack == NULL) {
        fprintf(stderr, "Speicher konnte nicht reserviert werden.\n");
        return;
    }
    int top = -1; ///< Initialize stack pointer to -1 (empty stack)

    ///< Push the initial low and high indices onto the stack
    stack[++top] = low;
    stack[++top] = high;

    ///< Continue until the stack is empty
    while (top >= 0) {
      ///< Pop the high and low indices for the current subarray
        high = stack[top--];
        low = stack[top--];

        ///< Partition the subarray and get the pivot index
        int pi = partition(arr, low, high, ascending);

        ///< If elements exist to the left of the pivot, push their indices onto the stack
        if (pi - 1 > low) {
            stack[++top] = low;
            stack[++top] = pi - 1;
        }
        ///< If elements exist to the right of the pivot, push their indices onto the stack
        if (pi + 1 < high) {
            stack[++top] = pi + 1;
            stack[++top] = high;
        }
    }
    free(stack);
}

/**
 * @brief Prints the elements of an array.
 *
 * @param arr Array to be printed.
 * @param size Number of elements in the array.
 */
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
        if ((i + 1) % 15 == 0) {
            printf("\n");
        }
    }
    if (size % 15 != 0) {
        printf("\n");
    }
}

/**
 * @brief Checks if a number exists in an array.
 *
 * @param arr Array to search in.
 * @param size Number of elements in the array.
 * @param number Number to search for.
 * @return true if the number exists, false otherwise.
 */
bool alreadyExist(int arr[], int size, int number) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == number) {
            return true; ///< Return true if the number is found
        }
    }
    return false;
}

/**
 * @brief Returns a random value in the range -32768 .. 32767.
 *
 * The C standard only guarantees RAND_MAX to be at least 32767, and on Windows it is
 * exactly that. A single rand() there never exceeds 32767, so "rand() % 65536 - 32768"
 * yields only negative values and covers half of the intended range. Two draws are
 * combined to produce the full 16 bits.
 */
static int randomValue(void) {
    int value = (rand() & 0x7FFF) | ((rand() & 0x1) << 15);
    return value - 32768;
}

/**
 * @brief Generates an ascending array of integers.
 *
 * @param arr Pointer to the array.
 * @param size Number of elements to generate.
 */
void getAscendingArray(int *arr, int size) {
    arr[0] = randomValue();
    for (int i = 1; i < size; i++) {
        arr[i] = arr[i - 1] + 1;
    }
}

/**
 * @brief Generates a descending array of integers.
 *
 * @param arr Pointer to the array.
 * @param size Number of elements to generate.
 */
void getDescendingArray(int *arr, int size) {
    arr[0] = randomValue();
    for (int i = 1; i < size; i++) {
        arr[i] = arr[i - 1] - 1;
    }
}

/**
 * @brief Generates an array with random unique integers.
 *
 * @param arr Array to be filled.
 * @param size Number of elements to generate.
 */
void getArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        int randomNumber;
        do {
            randomNumber = randomValue();
        } while (alreadyExist(arr, i, randomNumber));
        arr[i] = randomNumber;
    }
}

/**
 * @brief Verifies if the array is sorted correctly.
 *
 * @param arr Array to check.
 * @param size Number of elements in the array.
 * @param ascending Expected sort order: true for ascending, false for descending.
 */
void check(int arr[], int size, bool ascending) {
    for (int i = 0; i < size - 1; i++) {
        if ((ascending && arr[i] > arr[i + 1]) || (!ascending && arr[i] < arr[i + 1])) {
            printf("Fehler: Array ist nicht korrekt sortiert.\n");
            return;
        }
    }
    printf("Array ist korrekt sortiert.\n");
}

/**
 * @brief Copies the contents of one array to another.
 *
 * @param source Source array.
 * @param dest Destination array.
 * @param n Number of elements to copy.
 */
void copyArray(int source[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = source[i];
    }
}

/**
 * @brief Prints a formatted table of sorting times.
 *
 * @param times 3D array of timing results.
 * @param sizes Array of sizes for each test case.
 * @param num_sizes Number of size test cases.
 * @param category Category index (0 = Randomized, 1 = Ascending, 2 = Descending).
 */
void printTable(double times[][3][6], int sizes[], int num_sizes, int category) {
    const char *categories[] = {"Randomized", "Ascending", "Descending"};
    printf("\n%s Array:\n", categories[category]);
    printf("\n%-10s %-25s %-20s %-20s\n", "Size", "BubbleSort(A,D)", "QuickSort(A,D)", "InsertionSort(A,D)");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < num_sizes; i++) {
        printf("%-10d %-10.5f %-10.5f %-10.5f %-10.5f %-10.5f %-10.5f\n", sizes[i],
               times[i][category][0], times[i][category][1],
               times[i][category][2], times[i][category][3],
               times[i][category][4], times[i][category][5]);
    }
}

/**
 * @brief Prints a comparison table for Quick Sort implementations.
 *
 * @param times 2D array of timing results.
 * @param size Number of elements in the array.
 */
void printTable1(double times[][4], int size) {
    printf("\n%-15s %-25s %-20s\n", "Size", "Custom Quick(A,D)", "Stdlib Quick(A,D)");
    printf("---------------------------------------------------------------\n");

    printf("%-10d %-10.5f %-10.5f %-10.5f %-10.5f\n",
               size, times[0][0], times[0][1], times[0][2], times[0][3]);
}

/**
 * @brief Comparison function for ascending order (used with qsort).
 *
 * @param a Pointer to the first element.
 * @param b Pointer to the second element.
 * @return Negative if a < b, 0 if a == b, positive if a > b.
 */
int compareAscending(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

/**
 * @brief Comparison function for descending order (used with qsort).
 *
 * @param a Pointer to the first element.
 * @param b Pointer to the second element.
 * @return Negative if a > b, 0 if a == b, positive if a < b.
 */
int compareDescending(const void *a, const void *b) {
    return (*(int*)b - *(int*)a);
}

/**
 * @brief Generates a random string of specified length.
 *
 * @param string Pointer to the array where the string will be stored.
 * @param length Length of the string to generate.
 */
void random_string(char *string, int length) {
        const char stringinhalt[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
        for (int i = 0; i < length; i++) {
          ///< Select a random character from the 'stringinhalt' array
            string[i] = stringinhalt[rand() % (sizeof(stringinhalt) - 1)];
        }
        string[length] = '\0'; ///< End of the string
}

/**
 * @brief Prints an array of strings.
 *
 * @param arr Array of StringStruct containing strings.
 * @param size Number of elements in the array.
 */
void printStringArray(StringStruct arr[], int size) {
        for (int i = 0; i < size; i++) {
            printf("%s ", arr[i].randomString);
            if ((i + 1) % 15 == 0) {
                printf("\n");
            }
        }
        printf("\n");
}

/**
 * @brief Partitions an array of strings for the Quick Sort algorithm.
 *
 * @param arr Array of StringStruct to be partitioned.
 * @param low Starting index of the partition.
 * @param high Ending index of the partition.
 * @param ascending Sort order: true for ascending, false for descending.
 * @return The partition(pivot) index.
 */
int partitionString(StringStruct arr[], int low, int high, int ascending) {
        char *pivot = arr[high].randomString;
        int i = low - 1;
        for (int j = low; j < high; j++) {
            ///< Compare the current string with the pivot using strcmp
            ///< Ascending order: strcmp returns a value < 0 if arr[j] < pivot
            ///< Descending order: strcmp returns a value > 0 if arr[j] > pivot
            if ((ascending && strcmp(arr[j].randomString, pivot) < 0) ||
                (!ascending && strcmp(arr[j].randomString, pivot) > 0)) {
                i++;
                /// <Swap arr[i] and arr[j] to move the smaller string to the left
                StringStruct temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
                }
        }

        ///< Place the pivot string in its correct position
        StringStruct temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        return i + 1;
}

/**
 * @brief Sorts an array of strings using the Quick Sort algorithm (iterative).
 *
 * @param arr Array of StringStruct to be sorted.
 * @param low Starting index of the array.
 * @param high Ending index of the array.
 * @param ascending Sort order: true for ascending, false for descending.
 */
void quickSort_string(StringStruct arr[], int low, int high, int ascending) {
        int *stack = malloc((high - low + 1) * sizeof(int));
        int top = -1; ///< Empty stack

        ///< Push the initial low and high indices onto the stack
        stack[++top] = low;
        stack[++top] = high;

        ///< Continue until the stack is empty
        while (top >= 0) {
            ///< Pop the high and low indices for the current subarray
            high = stack[top--];
            low = stack[top--];
            int pi = partitionString(arr, low, high, ascending);

            ///< If elements exist to the left of the pivot, push their indices onto the stack
            if (pi - 1 > low) {
                stack[++top] = low;
                stack[++top] = pi - 1;
            }
            ///< If elements exist to the right of the pivot, push their indices onto the stack
            if (pi + 1 < high) {
                stack[++top] = pi + 1;
                stack[++top] = high;
            }
        }
        free(stack);
    }

/**
* @brief Generates random integers and stores them in an array and a linked list.
*
* @param arr Array to store random integers.
* @param head Pointer to the head of the linked list.
* @param size Number of random integers to generate.
*/
void generateRandomNumbers(int arr[], Node **head, int size) {
    for (int i = 0; i < size; i++) {
        int num = (rand() % 65534) - 32767;
        arr[i] = num;

        Node *newNode = (Node *)malloc(sizeof(Node));
        newNode->value = num;
        newNode->next = *head;
        *head = newNode;
    }
}

/**
 * @brief Prints the contents of a linked list.
 *
 * @param head Pointer to the head of the linked list.
 */
void printList(Node *head) {
    Node *current = head;
    int count = 0;
    while (current != NULL) {
        printf("%d ", current->value);
        count++;
        if (count % 15 == 0) {
            printf("\n");
        }
        current = current->next;
    }
    printf("\n");
}

/**
 * @brief Sorts a linked list using the Insertion Sort algorithm.
 *
 * @param head Pointer to the pointer of the head of the linked list.
 */
void insertionSortList(Node **head) {
    Node *sorted = NULL; ///< Initialize a new sorted list (empty initially)
    Node *current = *head; ///< Pointer to traverse the original list

    ///< Traverse the original list
    while (current != NULL) {
        Node *next = current->next; ///< Save the next node in the list for later

        ///< Case 1: Insert the current node at the beginning of the sorted list
        if (sorted == NULL || sorted->value >= current->value) {
            current->next = sorted; ///< Point current's next to the first node of the sorted list
            sorted = current; ///< Make current the new head of the sorted list

            ///< Case 2: Insert the current node somewhere after the first node in the sorted list
        } else {
            Node *temp = sorted;

            ///< Find the correct position to insert the current node in the sorted list
            while (temp->next != NULL && temp->next->value < current->value) {
                temp = temp->next; ///< Move to the next node in the sorted list
            }
            ///< Insert the current node after the node pointed to by temp
            current->next = temp->next; ///< Set current's next to the node after temp
            temp->next = current; ///< Set temp's next to the current node
        }
        ///< Move to the next node in the original list
        current = next;
    }
    ///< Set the head to point to the newly sorted list
    *head = sorted;
}

/**
 * @brief Prints a comparison table for array and linked list operations.
 *
 * @param initializationTime Time taken to initialize the data structures.
 * @param arraySortTime Time taken to sort the array.
 * @param listSortTime Time taken to sort the linked list.
 */
void printTable2(double initializationTime, double arraySortTime, double listSortTime) {
    printf("\nComparison Table:\n");
    printf("Data Structure | Initialization Time | Sorting Time\n");
    printf("------------------------------------------------------\n");
    printf("Array          | %.6f seconds       | %.6f seconds\n", initializationTime, arraySortTime);
    printf("List           | %.6f seconds       | %.6f seconds\n", initializationTime, listSortTime);
}

/**
 * @brief Frees the memory allocated for a linked list.
 *
 * @param head Pointer to the head of the linked list.
 */
void freeList(Node *head) {
    Node *current = head;
    ///< Traverse the list, freeing each node
    while (current != NULL) {
        Node *next = current->next; ///< Save the next node before freeing current
        free(current);
        current = next; ///< Move to the next node
    }
}