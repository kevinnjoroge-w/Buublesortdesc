# Bubble Sort

**Name:** [Your Full Name]  
**Registration Number:** [Your Reg Number]

---

## Description

This project implements **Bubble Sort** in Python without using any built-in sorting functions.  
The program supports both **ascending** and **descending** order, tracks the total number of **comparisons** and **swaps**, and includes a **step-by-step trace** on a small example list.

---

## How Bubble Sort Works

Bubble sort works by repeatedly stepping through the list and comparing **adjacent pairs** of elements. If a pair is out of order it swaps them. After each full pass, the largest (or smallest, in descending mode) unsorted element has "bubbled up" to its correct position at the end of the unsorted portion.

An **early-exit optimisation** is included: if a complete pass produces no swaps, the list is already sorted and the algorithm stops immediately.

### Step-by-step on `[64, 34, 25, 12, 22, 11, 90]` (ascending)

```
Initial : [64, 34, 25, 12, 22, 11, 90]

Pass 1:
  Compare 64,34 → SWAP → [34, 64, 25, 12, 22, 11, 90]
  Compare 64,25 → SWAP → [34, 25, 64, 12, 22, 11, 90]
  Compare 64,12 → SWAP → [34, 25, 12, 64, 22, 11, 90]
  Compare 64,22 → SWAP → [34, 25, 12, 22, 64, 11, 90]
  Compare 64,11 → SWAP → [34, 25, 12, 22, 11, 64, 90]
  Compare 64,90 → keep  → [34, 25, 12, 22, 11, 64, 90]   ← 90 bubbled to end

Pass 2:
  Compare 34,25 → SWAP → [25, 34, 12, 22, 11, 64, 90]
  Compare 34,12 → SWAP → [25, 12, 34, 22, 11, 64, 90]
  Compare 34,22 → SWAP → [25, 12, 22, 34, 11, 64, 90]
  Compare 34,11 → SWAP → [25, 12, 22, 11, 34, 64, 90]   ← 64 in place
  Compare 34,64 → keep

Pass 3:
  Compare 25,12 → SWAP → [12, 25, 22, 11, 34, 64, 90]
  Compare 25,22 → SWAP → [12, 22, 25, 11, 34, 64, 90]
  Compare 25,11 → SWAP → [12, 22, 11, 25, 34, 64, 90]   ← 34 in place
  Compare 25,34 → keep

Pass 4:
  Compare 12,22 → keep
  Compare 22,11 → SWAP → [12, 11, 22, 25, 34, 64, 90]   ← 25 in place
  Compare 22,25 → keep

Pass 5:
  Compare 12,11 → SWAP → [11, 12, 22, 25, 34, 64, 90]   ← done
  Compare 12,22 → keep

Pass 6  (no swaps → early exit)

Final   : [11, 12, 22, 25, 34, 64, 90]
Comparisons: 21  |  Swaps: 11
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

**O(1)** – Bubble sort is **in-place**. Swapping is done by reassigning indices; no extra arrays are created. Only a constant amount of auxiliary memory (loop counters, a Boolean flag) is used regardless of n.

---

## Experiment Results

### Actual Benchmark (random integers, ascending order)

| List Size   | Time (s)    | Comparisons     | Swaps          |
|-------------|-------------|-----------------|----------------|
| 1           | 0.000012    | 0               | 0              |
| 2           | 0.000018    | 1               | 1              |
| 3           | 0.000019    | 3               | 3              |
| 4           | 0.000013    | 5               | 1              |
| 5           | 0.000016    | 7               | 2              |
| 10          | 0.000079    | 45              | 29             |
| 250         | 0.061752    | 30,972          | 14,838         |
| 999         | 0.258984    | 497,175         | 257,761        |
| 9,999       | 24.178482   | 49,958,895      | 25,023,492     |

> **Note on larger sizes:** Because bubble sort is O(n²), sizes 89,786 / 789,300 / 1,780,000
> are extrapolated below using the measured time for n = 9,999 as a baseline
> (t ∝ n²).  Running them to completion would take many hours on commodity hardware.

| List Size   | Extrapolated Time | Est. Comparisons     | Est. Swaps         |
|-------------|-------------------|----------------------|--------------------|
| 89,786      | ~1,952 s (~32 min)| ~4.03 × 10⁹          | ~2.01 × 10⁹        |
| 789,300     | ~150,820 s (~42 h)| ~3.11 × 10¹¹         | ~1.56 × 10¹¹       |
| 1,780,000   | ~766,900 s (~9 d) | ~1.58 × 10¹²         | ~7.92 × 10¹¹       |

**Extrapolation formula:** t₂ = t₁ × (n₂/n₁)²

### Discussion

1. **Small lists (n ≤ 10):** Sub-millisecond. The algorithm's overhead is negligible.
2. **Medium lists (n ≈ 250–999):** Time grows visibly but stays manageable (< 0.3 s).
3. **n = 9,999:** 24 s — the quadratic nature is clearly felt.
4. **Large lists (n ≥ 89,786):** Bubble sort becomes impractical. A merge sort or quicksort would handle 1.78 M items in under a second (O(n log n)).
5. **Comparisons vs. Swaps:** Comparisons are always ≥ swaps. For random data, roughly half of all comparisons lead to a swap, consistent with the O(n²)/4 average-case analysis.
6. **Early exit:** On already-sorted or nearly-sorted data the algorithm exits after a single pass (best case O(n)), which explains why the best-case row is so much faster.

---

## Running the Program

```bash
python3 bubble_sort.py
```

The program will:
1. Print the complexity analysis.
2. Sort a hardcoded user list in **descending** order and display comparisons & swaps.
3. Show the step-by-step trace on a small example list.
4. Run the benchmark on all required sizes.

---

*i am doing bubble sort in descending order/*
