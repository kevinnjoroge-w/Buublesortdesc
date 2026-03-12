# Bubble Sort Assignment

**Name:** [Your Name]  
**Registration Number:** [Your Reg Number]

## Description
This is my C program for the Bubble Sort algorithim. I didn't use any built in sort methods, I just built it from scratch using two loops. It can sort in both ascending and descending order based on a flag variable.
Also it tracks things like how many comparisons and swaps the code does.

## How it works (My words)
Bubble sort is basically just checking two items next to each other in an array. If the left one is bigger than the right one, you swap them. You keep doing this from start to end, and by the end of the looping, the biggest number "bubbles" up to the end of the array. Then you repeat until you don't do any more swaps. I added a `flag` variable so that if a pass happens and 0 swaps are made, the loops just `break` early to save time.

### Trace / Step by step 
I traced `[64, 34, 25, 12, 22, 11, 90]`:

Pass 1:
- 64 and 34 -> SWAPPED [34, 64, 25...]
- 64 and 25 -> SWAPPED [34, 25, 64...]
- 64 and 12 -> SWAPPED [34, 25, 12, 64...]
(It basically pushes 64 all the way down until it hits 90, which is larger, so 90 stays at the end).

Eventually on Pass 6:
- Compare 11 and 12 -> no swap 
Array is sorted early stop.
Final: `[11, 12, 22, 25, 34, 64, 90]`
Total comparisons: 21, Total swaps: 14

## Complexity
- **Best case time:** O(n) - This happens if the list is already sorted. The flag variable sees 0 swaps on the very first pass and breaks the loop early.
- **Average case time:** O(n^2) - Average messy data.
- **Worst case time:** O(n^2) - This is for when the list is backwards (Descending but we want Ascending), so it has to do maximum possible swaps.

**Space Complexity:** O(1)
Because I just used a couple variables like `temp`, `i`, `j`, and `flag`. I didn't need to make any new arrays, I just swap them in place.

## Experiment Results (Benchmark)

Here is my test on different sizes of arrays using completely random numbers:

| Data Size  | Time Taken (s) | Comparisons  | Swaps       |
|------------|----------------|--------------|-------------|
| 1          | 0.000015       | 0            | 0           |
| 2          | 0.000003       | 1            | 0           |
| 5          | 0.000005       | 9            | 4           |
| 10         | 0.000005       | 44           | 21          |
| 250        | 0.000346       | 30972        | 15510       |
| 999        | 0.005954       | 497798       | 246624      |
| 9999       | 0.553096       | 49966665     | 24973097    |
| 89786      | 43.329489      | 4030572475   | 2015812736  |

Note: As you can see by 89k elements it takes my PC almost a whole minute. Since Bubble sort is O(n^2), the time grows quadratically. 
For the really big assignment numbers (789,300 and 1,780,000), running them would actually crash or freeze my computer for hours. So I calculated an estimate based on the math formula `Time2 = Time1 * (Size2 / Size1)^2`.

- **Estimate for 789,300:** ~3300 seconds (almost an hour!)
- **Estimate for 1,780,000:** ~17000 seconds (almost 5 hours!)

## How to run my code
```
gcc bubble_sort.c -o bubble_sort
./bubble_sort
```

---
*i am doing bubble sort in descending order/*
