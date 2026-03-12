"""
Bubble Sort Implementation
==========================
Author  : [Your Name]
Reg No  : [Your Reg Number]

Supports ascending and descending order.
Tracks comparisons and swaps.
Includes step-by-step trace and benchmarking.
"""

import random
import time


# ---------------------------------------------------------------------------
# Core Sort
# ---------------------------------------------------------------------------

def bubble_sort(arr, order="ascending", verbose=False):
    """
    Sort *arr* in-place using bubble sort.

    Parameters
    ----------
    arr     : list of int – the list to sort (modified in place)
    order   : "ascending" or "descending"
    verbose : if True, print each pass (use only for small lists)

    Returns
    -------
    comparisons : int – total number of element comparisons
    swaps       : int – total number of element swaps
    """
    n = len(arr)
    comparisons = 0
    swaps = 0

    for i in range(n - 1):
        swapped_this_pass = False

        for j in range(n - 1 - i):
            comparisons += 1

            # Decide whether to swap based on the desired order
            should_swap = (
                arr[j] > arr[j + 1] if order == "ascending"
                else arr[j] < arr[j + 1]
            )

            if should_swap:
                arr[j], arr[j + 1] = arr[j + 1], arr[j]
                swaps += 1
                swapped_this_pass = True

        if verbose:
            print(f"  Pass {i + 1}: {arr}")

        # Early termination: if no swaps occurred, the list is already sorted
        if not swapped_this_pass:
            break

    return comparisons, swaps


# ---------------------------------------------------------------------------
# Step-by-step trace helper
# ---------------------------------------------------------------------------

def trace_example():
    """Show bubble sort step-by-step on a small list."""
    example = [64, 34, 25, 12, 22, 11, 90]
    print("=" * 60)
    print("STEP-BY-STEP TRACE  (ascending order)")
    print("=" * 60)
    print(f"Initial list : {example}\n")

    n = len(example)
    comparisons = 0
    swaps = 0

    for i in range(n - 1):
        print(f"--- Pass {i + 1} ---")
        swapped_this_pass = False

        for j in range(n - 1 - i):
            a, b = example[j], example[j + 1]
            comparisons += 1

            if a > b:
                example[j], example[j + 1] = b, a
                swaps += 1
                swapped_this_pass = True
                action = f"SWAP  {a} ↔ {b}"
            else:
                action = f"keep  {a}, {b}"

            print(f"  Compare index {j} & {j+1}: {action}  → {example}")

        print(f"  End of pass {i + 1}: {example}\n")

        if not swapped_this_pass:
            print("  (No swaps this pass – list is sorted, stopping early)\n")
            break

    print(f"Final sorted list : {example}")
    print(f"Total comparisons : {comparisons}")
    print(f"Total swaps       : {swaps}")
    print()


# ---------------------------------------------------------------------------
# Benchmark helper
# ---------------------------------------------------------------------------

def benchmark(sizes, order="ascending"):
    """Run bubble sort on lists of various sizes and report stats."""
    header = (
        f"{'Size':>12} | {'Time (s)':>12} | {'Comparisons':>14} | {'Swaps':>12}"
    )
    sep = "-" * len(header)

    print("=" * 60)
    print(f"BENCHMARK  –  {order.upper()} order")
    print("=" * 60)
    print(header)
    print(sep)

    results = []

    for size in sizes:
        # Build a random list for each size
        data = [random.randint(0, 10_000_000) for _ in range(size)]

        start = time.perf_counter()
        comparisons, swaps = bubble_sort(data, order=order)
        elapsed = time.perf_counter() - start

        print(f"{size:>12,} | {elapsed:>12.6f} | {comparisons:>14,} | {swaps:>12,}")
        results.append((size, elapsed, comparisons, swaps))

    print()
    return results


# ---------------------------------------------------------------------------
# Sort a user-supplied (or hardcoded) list
# ---------------------------------------------------------------------------

def sort_and_display(lst, order="descending"):
    """Sort *lst* and print the result with stats."""
    print("=" * 60)
    print(f"SORTING A USER LIST  –  {order.upper()} order")
    print("=" * 60)
    print(f"Input  : {lst}")

    lst_copy = lst[:]
    comparisons, swaps = bubble_sort(lst_copy, order=order)

    print(f"Output : {lst_copy}")
    print(f"Comparisons : {comparisons:,}")
    print(f"Swaps       : {swaps:,}")
    print()


# ---------------------------------------------------------------------------
# Complexity analysis (printed once for reference)
# ---------------------------------------------------------------------------

def print_complexity():
    print("=" * 60)
    print("COMPLEXITY ANALYSIS")
    print("=" * 60)
    print("""
Algorithm : Bubble Sort

HOW IT WORKS
------------
Bubble sort repeatedly steps through the list, compares
adjacent elements and swaps them if they are in the wrong
order.  After each full pass the largest unsorted element
"bubbles up" to its correct position at the end of the
unsorted portion.  With the early-exit optimisation used
here, the algorithm stops as soon as a complete pass
produces no swaps – meaning the list is already sorted.

TIME COMPLEXITY
---------------
  Best case    O(n)        – list is already sorted; the
                             first pass finds no swaps and
                             the algorithm exits immediately
                             after n-1 comparisons.

  Average case O(n²)       – random data; roughly n²/4
                             comparisons and n²/4 swaps on
                             average.

  Worst case   O(n²)       – list is in reverse order;
                             every pass performs the maximum
                             number of swaps:
                             (n-1) + (n-2) + … + 1 = n(n-1)/2

SPACE COMPLEXITY
----------------
  O(1)  –  Bubble sort is an in-place algorithm.  Only a
           constant amount of extra memory is used (loop
           counters, a temporary variable for swapping).
           No auxiliary arrays are allocated regardless of
           the input size.
""")


# ---------------------------------------------------------------------------
# Entry point
# ---------------------------------------------------------------------------

if __name__ == "__main__":
    # 1. Print complexity analysis
    print_complexity()

    # 2. Sort a hardcoded user list (descending – as per assignment)
    user_list = [38, 7, 3, 19, 99, 45, 2, 81, 14, 56]
    sort_and_display(user_list, order="descending")

    # 3. Step-by-step trace on a small example
    trace_example()

    # 4. Benchmark on multiple list sizes
    SIZES = [1, 2, 3, 4, 5, 10, 250, 999, 9999, 89786, 789300, 1_780_000]
    benchmark(SIZES, order="ascending")
    benchmark(SIZES, order="descending")
