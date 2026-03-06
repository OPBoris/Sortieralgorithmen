#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#define STRING_SIZE 5
#include <stdbool.h>

typedef struct {
    char randomString[STRING_SIZE + 1];
} StringStruct;

typedef struct Node {
    int value;
    struct Node* next;
} Node;

void sort(int *a, int *b);
void bubbleSort(int arr[], int size, bool ascending);
void insertionSort(int arr[], int size, bool ascending);
int partition(int arr[], int low, int high, bool ascending);
void quickSort(int arr[], int low, int high, bool ascending);
void printArray(int arr[], int size);
bool alreadyExist(int arr[], int size, int number);
void getAscendingArray(int *arr, int size);
void getDescendingArray(int *arr, int size);
void getArray(int arr[], int size);
void check(int arr[], int size, bool ascending);
void copyArray(int source[], int dest[], int n);
void printTable(double times[][3][6], int sizes[], int num_sizes, int category);
void printTable1(double times[][4], int size);
int compareAscending(const void *a, const void *b);
int compareDescending(const void *a, const void *b);
void random_string(char *string, int length);
void printStringArray(StringStruct arr[], int size);
int partitionString(StringStruct arr[], int low, int high, int ascending);
void quickSort_string(StringStruct arr[], int low, int high, int ascending);
void generateRandomNumbers(int arr[], Node **head, int n);
void printList(Node *head);
void insertionSortList(Node **head);
void printTable2(double initializationTime, double arraySortTime, double listSortTime);
void freeList(Node *head);

#endif //FUNCTIONS_H