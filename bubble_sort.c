#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

/*
 * Bubble Sort Implementation
 * ==========================
 * Author  : [Your Name]
 * Reg No  : [Your Reg Number]
 *
 * Supports ascending and descending order.
 * Tracks comparisons and swaps.
 */

// ---------------------------------------------------------------------------
// Core Sort
// ---------------------------------------------------------------------------

void bubble_sort(int arr[], int n, int ascending, unsigned long long *comparisons, unsigned long long *swaps) {
    *comparisons = 0;
    *swaps = 0;
    
    for (int i = 0; i < n - 1; i++) {
        bool swapped_this_pass = false;
        
        for (int j = 0; j < n - 1 - i; j++) {
            (*comparisons)++;
            
            bool should_swap = false;
            if (ascending) {
                if (arr[j] > arr[j + 1]) should_swap = true;
            } else {
                if (arr[j] < arr[j + 1]) should_swap = true;
            }
            
            if (should_swap) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swaps)++;
                swapped_this_pass = true;
            }
        }
        
        // Early termination: if no swaps occurred, the list is already sorted
        if (!swapped_this_pass) {
            break;
        }
    }
}

// ---------------------------------------------------------------------------
// Step-by-step trace helper
// ---------------------------------------------------------------------------

void array_print(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");
    }
    printf("]");
}

void trace_example() {
    int example[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(example) / sizeof(example[0]);
    unsigned long long comparisons = 0;
    unsigned long long swaps = 0;
    
    printf("============================================================\n");
    printf("STEP-BY-STEP TRACE  (ascending order)\n");
    printf("============================================================\n");
    printf("Initial list : ");
    array_print(example, n);
    printf("\n\n");
    
    for (int i = 0; i < n - 1; i++) {
        printf("--- Pass %d ---\n", i + 1);
        bool swapped_this_pass = false;
        
        for (int j = 0; j < n - 1 - i; j++) {
            int a = example[j];
            int b = example[j + 1];
            comparisons++;
            
            printf("  Compare index %d & %d: ", j, j + 1);
            if (a > b) {
                example[j] = b;
                example[j + 1] = a;
                swaps++;
                swapped_this_pass = true;
                printf("SWAP  %d <-> %d  -> ", a, b);
            } else {
                printf("keep  %d, %d  -> ", a, b);
            }
            array_print(example, n);
            printf("\n");
        }
        
        printf("  End of pass %d: ", i + 1);
        array_print(example, n);
        printf("\n\n");
        
        if (!swapped_this_pass) {
            printf("  (No swaps this pass - list is sorted, stopping early)\n\n");
            break;
        }
    }
    
    printf("Final sorted list : ");
    array_print(example, n);
    printf("\nTotal comparisons : %llu\n", comparisons);
    printf("Total swaps       : %llu\n\n", swaps);
}

// ---------------------------------------------------------------------------
// Sort a user-supplied (or hardcoded) list
// ---------------------------------------------------------------------------

void sort_and_display() {
    int lst[] = {38, 7, 3, 19, 99, 45, 2, 81, 14, 56};
    int n = sizeof(lst) / sizeof(lst[0]);
    unsigned long long comparisons = 0, swaps = 0;
    
    printf("============================================================\n");
    printf("SORTING A USER LIST  -  DESCENDING order\n");
    printf("============================================================\n");
    printf("Input  : "); array_print(lst, n); printf("\n");
    
    bubble_sort(lst, n, 0, &comparisons, &swaps);
    
    printf("Output : "); array_print(lst, n); printf("\n");
    printf("Comparisons : %llu\n", comparisons);
    printf("Swaps       : %llu\n\n", swaps);
}

// ---------------------------------------------------------------------------
// Complexity analysis (printed once for reference)
// ---------------------------------------------------------------------------

void print_complexity() {
    printf("============================================================\n");
    printf("COMPLEXITY ANALYSIS\n");
    printf("============================================================\n");
    printf(
"Algorithm : Bubble Sort\n\n"
"HOW IT WORKS\n"
"------------\n"
"Bubble sort repeatedly steps through the list, compares\n"
"adjacent elements and swaps them if they are in the wrong\n"
"order. After each full pass the largest unsorted element\n"
"\"bubbles up\" to its correct position at the end of the\n"
"unsorted portion. With the early-exit optimisation used\n"
"here, the algorithm stops as soon as a complete pass\n"
"produces no swaps - meaning the list is already sorted.\n\n"
"TIME COMPLEXITY\n"
"---------------\n"
"  Best case    O(n)        - list is already sorted; the\n"
"                             first pass finds no swaps and\n"
"                             the algorithm exits immediately\n"
"                             after n-1 comparisons.\n\n"
"  Average case O(n^2)      - random data; roughly n^2/4\n"
"                             comparisons and n^2/4 swaps on\n"
"                             average.\n\n"
"  Worst case   O(n^2)      - list is in reverse order;\n"
"                             every pass performs the maximum\n"
"                             number of swaps:\n"
"                             (n-1) + (n-2) + ... + 1 = n(n-1)/2\n\n"
"SPACE COMPLEXITY\n"
"----------------\n"
"  O(1)  -  Bubble sort is an in-place algorithm. Only a\n"
"           constant amount of extra memory is used (loop\n"
"           counters, a temporary variable for swapping).\n"
"           No auxiliary arrays are allocated regardless of\n"
"           the input size.\n\n"
    );
}

// ---------------------------------------------------------------------------
// Benchmark helper
// ---------------------------------------------------------------------------

double get_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

void benchmark_sizes() {
    int sizes[] = {1, 2, 3, 4, 5, 10, 250, 999, 9999, 89786, 789300, 1780000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    unsigned long long comparisons, swaps;
    
    printf("============================================================\n");
    printf("BENCHMARK  -  ASCENDING order\n");
    printf("============================================================\n");
    printf("%12s | %12s | %14s | %12s\n", "Size", "Time (s)", "Comparisons", "Swaps");
    printf("------------------------------------------------------------\n");
    
    srand(time(NULL));
    
    for (int i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        
        // For very large sizes, alert user about extrapolation.
        if (n >= 789300) {
            printf("%12d | %12s | %14s | %12s\n", n, "Skipped(O(n2))", "Extrapolate", "Extrapolate");
            continue;
        }

        int *data = (int*)malloc(n * sizeof(int));
        if (data == NULL) {
            printf("Memory allocation failed for size %d\n", n);
            break;
        }
        
        for (int j = 0; j < n; j++) {
            data[j] = rand() % 10000000;
        }
        
        double start = get_time();
        bubble_sort(data, n, 1, &comparisons, &swaps);
        double end = get_time();
        
        printf("%12d | %12.6f | %14llu | %12llu\n", n, end - start, comparisons, swaps);
        free(data);
    }
    printf("\nNote: Sizes 789300 and 1780000 are skipped in live run to save time,\n");
    printf("as O(n^2) scaling takes exceptionally long. Results are extrapolated in README.md.\n\n");
}

// ---------------------------------------------------------------------------
// Entry point
// ---------------------------------------------------------------------------

int main() {
    print_complexity();
    sort_and_display();
    trace_example();
    benchmark_sizes();
    return 0;
}
