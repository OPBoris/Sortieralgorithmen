# Sorting Algorithms

Six exercises on sorting in C, built around one shared implementation of Bubble Sort, Insertion
Sort and Quicksort. Written during my studies in Information and Communication Systems at
FH Technikum Wien.

Each exercise is a separate program that uses the same algorithms from `Include/`, so the same
code is put under a different demand every time: raw correctness first, then speed, then data
types other than integers, then a structure that cannot be indexed.

| Exercise | Subject |
| --- | --- |
| 1.1 | Base implementation of the three algorithms, with a correctness check after each run |
| 1.2 | Run time across seven array sizes, from 8 to 32768 elements, on random, ascending and descending input |
| 1.3 | Comparability: the same sort repeated 20 times, with minimum, maximum and mean |
| 1.4 | Sorting strings instead of numbers |
| 1.5 | Sorting a linked list, compared against the same data in an array |
| 1.6 | The same task handed to the standard library's `qsort` |

## What the measurements show

Random input, 32768 elements, ascending and descending, in seconds:

| Algorithm | Ascending | Descending |
| --- | --- | --- |
| Bubble Sort | 1.95 | 2.29 |
| Insertion Sort | 0.45 | 0.46 |
| Quicksort | 0.0032 | 0.0032 |

Six hundred times between the first row and the last, on data that fits in a quarter of a
megabyte. That gap is the whole point of exercise 1.2, and it is invisible on ten elements.

Exercise 1.6 puts the same Quicksort next to the standard library:

| | Ascending | Descending |
| --- | --- | --- |
| Quicksort from `Include/` | 0.0032 | 0.0031 |
| `qsort` from the C library | 0.0032 | 0.0030 |

## A note on the pivot

Quicksort here takes the last element as the pivot. On random input that is fine, as the numbers
above show. On input that is already sorted it is the worst possible choice: every partition
splits off a single element, the recursion becomes a chain of length n, and the algorithm degrades
to O(n²). Measured on the same 32768 elements, sorted input takes **0.64 seconds** against 0.0032
for random input — two hundred times slower, with no change to the code.

That is worth knowing before using a textbook Quicksort on data that may arrive pre-sorted. A
median-of-three pivot or a random pivot removes the problem.

## Structure

```
Include/functions.c, functions.h   the three sorting algorithms, shared by every exercise
Abteilung1.1 … 1.6/main.c          one program per exercise
main_menu.c                        menu that launches the individual exercises
Makefile                           builds the menu and all six programs
```

The source is documented with Doxygen comments.

## Building and running

In the project root:

```bash
make
./mainmenu
```

The menu then guides you through the exercises. `make clean` removes the executables.
Exercise 1.2 runs all three algorithms over seven sizes and three input shapes and takes
well under a minute.

## Author

Boris Opačić-Perić
