#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 * Bubble Sort Implementation
 * Author: [Your Name]
 * Reg No: [Your Reg Number]
 */

// Global var just in case
int total_runs = 0;

void bubble_sort(int arr[], int n, int asc, long *comp, long *swaps) {
    *comp = 0;
    *swaps = 0;
    int i, j;
    int temp;
    
    // sorting logic
    for (i = 0; i < n - 1; i++) {
        int flag = 0; // checking if swapped
        
        for (j = 0; j < n - 1 - i; j++) {
            (*comp)++;
            
            int should_swap = 0;
            if (asc == 1) {
                if (arr[j] > arr[j + 1]) {
                    should_swap = 1;
                }
            } else {
                if (arr[j] < arr[j + 1]) {
                    should_swap = 1;
                }
            }
            
            if (should_swap == 1) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swaps)++;
                flag = 1;
               // printf("swapped %d and %d\n", arr[j], arr[j+1]); // debug
            }
        }
        
        if (flag == 0) {
            break; // optimized bubble sort
        }
    }
}

void print_arr(int arr[], int size) {
    printf("[");
    for(int i=0; i<size; i++){
        printf("%d", arr[i]);
        if(i < size-1) printf(", ");
    }
    printf("]");
}

void step_by_step_trace() {
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = 7;
    long c = 0, s = 0;
    
    printf("\n--- Step by step trace (Descending) ---\n");
    printf("Initial array: ");
    print_arr(arr, n);
    printf("\n\n");
    
    for (int i = 0; i < n - 1; i++) {
        printf("Pass %d:\n", i + 1);
        int swapped = 0;
        
        for (int j = 0; j < n - 1 - i; j++) {
            c++;
            printf("  Compare %d and %d -> ", arr[j], arr[j+1]);
            
            if (arr[j] < arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                s++;
                swapped = 1;
                printf("SWAPPED ");
            } else {
                printf("no swap ");
            }
            // print the inner state
            print_arr(arr, n);
            printf("\n");
        }
        printf("End of Pass %d\n\n", i + 1);
        if (swapped == 0) {
            printf("Array is sorted early stop.\n\n");
            break;
        }
    }
    printf("Final array: ");
    print_arr(arr, n);
    printf("\nTotal comparisons: %ld\nTotal swaps: %ld\n\n", c, s);
}

void sort_user_list() {
    int my_list[] = {38, 7, 3, 19, 99, 45, 2, 81, 14, 56};
    int size = 10;
    long comparisons = 0;
    long swaps = 0;
    int unused_var = 0; // i think i needed this for something else

    printf("--- Sorting hardcoded list in DESCENDING order ---\n");
    printf("Input: "); 
    print_arr(my_list, size); 
    printf("\n");
    
    bubble_sort(my_list, size, 0, &comparisons, &swaps); // 0 for descending
    
    printf("Output: "); 
    print_arr(my_list, size); 
    printf("\n");
    printf("Total Comparisons: %ld\n", comparisons);
    printf("Total Swaps: %ld\n\n", swaps);
}

void run_experiments() {
    // These are the sizes given in the assignment
    int test_sizes[] = {1, 2, 3, 4, 5, 10, 250, 999, 9999, 89786}; 
    int num_tests = 10; 
    long comp=0, swaps=0;
    
    printf("\n--- Experiments (Descending Order) ---\n");
    printf("Size \t Time(s) \t Comparisons \t Swaps\n");
    printf("---------------------------------------------------\n");
    
    srand(time(NULL)); // random seed
    
    for (int i=0; i < num_tests; i++) {
        int n = test_sizes[i];
        int *data = (int *)malloc(n * sizeof(int));
        
        for (int k = 0; k < n; k++) {
            data[k] = rand() % 10000; // fill with random nums
        }
        
        clock_t start = clock();
        bubble_sort(data, n, 0, &comp, &swaps); // 0 for descending
        clock_t end = clock();
        
        double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        
        printf("%d \t %f \t %ld \t %ld\n", n, time_taken, comp, swaps);
        free(data);
    }
    
    printf("\nNote: Sizes 789300 and 1780000 were not run here because my PC hangs.\n");
    printf("They are too slow for O(n^2). Check README for estimated times.\n\n");
}

void print_complexities() {
    printf("=== Bubble Sort Complexities ===\n");
    printf("Time Complexity:\n");
    printf(" - Best case:  O(n) (When list is already sorted descending, flag stops it)\n");
    printf(" - Average:    O(n^2)\n");
    printf(" - Worst case: O(n^2) (When list is in ascending order instead of descending)\n\n");
    printf("Space Complexity:\n");
    printf(" - O(1) mostly since we just use variables like temp, i, j\n");
    printf("================================\n\n");
}

int main() {
    print_complexities();
    sort_user_list();
    step_by_step_trace();
    run_experiments();
    
    return 0;
}
