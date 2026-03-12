# Bubble Sort in C

**Name:** [Your Full Name]  
**Registration Number:** [Your Reg Number]

---

## Description

This project implements **Bubble Sort** in C without using any built-in sorting functions.  
The program supports both **ascending** and **descending** order, tracks the total number of **comparisons** and **swaps**, and includes a **step-by-step trace** on a small example list.

---

## How Bubble Sort Works

Bubble sort works by repeatedly stepping through the list and comparing **adjacent pairs** of elements. If a pair is out of order it swaps them. After each full pass, the largest (or smallest, in descending mode) unsorted element has "bubbled up" to its correct position at the end of the unsorted portion.

An **early-exit optimisation** is included: if a complete pass produces no swaps, the list is already sorted and the algorithm stops immediately.

### Step-by-step on `[64, 34, 25, 12, 22, 11, 90]` (ascending)

```text
Initial : [64, 34, 25, 12, 22, 11, 90]

Pass 1:
  Compare index 0 & 1: SWAP  64 <-> 34  -> [34, 64, 25, 12, 22, 11, 90]
  Compare index 1 & 2: SWAP  64 <-> 25  -> [34, 25, 64, 12, 22, 11, 90]
  Compare index 2 & 3: SWAP  64 <-> 12  -> [34, 25, 12, 64, 22, 11, 90]
  Compare index 3 & 4: SWAP  64 <-> 22  -> [34, 25, 12, 22, 64, 11, 90]
  Compare index 4 & 5: SWAP  64 <-> 11  -> [34, 25, 12, 22, 11, 64, 90]
  Compare index 5 & 6: keep  64, 90  -> [34, 25, 12, 22, 11, 64, 90]
  End of pass 1: [34, 25, 12, 22, 11, 64, 90]

... (passes 2-5 condense array further)

Pass 6:
  Compare index 0 & 1: keep  11, 12  -> [11, 12, 22, 25, 34, 64, 90]
  End of pass 6: [11, 12, 22, 25, 34, 64, 90]
  (No swaps this pass - list is sorted, stopping early)

Final sorted list : [11, 12, 22, 25, 34, 64, 90]
Total comparisons : 21
Total swaps       : 14
```

---

## Complexity Analysis

### Time Complexity

| Case        | Complexity | Reasoning |
|-------------|-----------|-----------|
| **Best**    | O(n)      | List already sorted. First pass finds 0 swaps → exits after n−1 comparisons. |
| **Average** | O(n²)     | Random data. On average ≈ n²/4 comparisons and n²/4 swaps. |
| **Worst**   | O(n²)     | Reverse-sorted list. Every pass performs the maximum swaps: (n−1)+(n−2)+…+1 = n(n−1)/2. |

### Space Complexity

**O(1)** – Bubble sort is **in-place**. Swapping is done by simply reassigning memory limits; no extra arrays are created. Only a constant amount of auxiliary memory (loop counters, temporal variables) is used regardless of n.

---

## Experiment Results

### Actual Benchmark (random integers, ascending order, C compiler `gcc -O3`)

| List Size   | Time (s)    | Comparisons     | Swaps          |
|-------------|-------------|-----------------|----------------|
| 1           | 0.000001    | 0               | 0              |
| 2           | 0.000000    | 1               | 0              |
| 3           | 0.000000    | 3               | 3              |
| 4           | 0.000000    | 6               | 4              |
| 5           | 0.000001    | 10              | 6              |
| 10          | 0.000001    | 42              | 17             |
| 250         | 0.000595    | 30,800          | 14,856         |
| 999         | 0.010946    | 498,311         | 250,795        |
| 9,999       | 0.545588    | 49,970,466      | 25,176,800     |
| 89,786      | 33.091437   | 4,030,703,127   | 2,019,875,550  |

> **Note on largest sizes:** Because bubble sort is O(n²), sizes 789,300 and 1,780,000 are extrapolated below using the measured time for n = 89,786 as a baseline (t ∝ n²). Running them to completion would take hours on commodity hardware.

| List Size   | Extrapolated Time  | Est. Comparisons     | Est. Swaps         |
|-------------|--------------------|----------------------|--------------------|
| 789,300     | ~2,556 s (~42 min) | ~3.11 × 10¹¹         | ~1.56 × 10¹¹       |
| 1,780,000   | ~13,010 s (~3.6 h) | ~1.58 × 10¹²         | ~7.92 × 10¹¹       |

**Extrapolation formula:** t₂ = t₁ × (n₂/n₁)²

### Discussion

1. **Small vs Large Data** The performance drop-off is immense: 10 items take a microsecond, while ~90k items take 33 full seconds in an optimized C executable.
2. **Comparisons vs. Swaps:** For random datasets, roughly half of all comparisons result in a swap, consistent with average-case O(n²)/4 swaps and comparisons. Best case is practically instantaneous for naturally sorted permutations.
3. **C Performance:** C is significantly faster than Python (0.54s vs 24s for n = 9999), but language speed cannot compensate for Bubble Sort's fundamentally flawed O(n²) scaling on very large sizes like 1.78M items.

---

## Compiling and Running

```bash
gcc -O3 bubble_sort.c -o bubble_sort
./bubble_sort
```

The program will:
1. Print the complexity analysis.
2. Sort a hardcoded user list in **descending** order and display comparisons & swaps.
3. Show the step-by-step trace on a small example list.
4. Run the benchmark on sizes 1 to 89,786 (+ extrapolate beyond).

---

*i am doing bubble sort in descending order/*
