# DAA Assignment – Set 1

> **Design and Analysis of Algorithms**  
> Three classical problems solved with Divide & Conquer, Decrease & Conquer, and Dynamic Programming.

---

## Algorithms Implemented

| # | Problem | Strategy | Time Complexity | Space |
|---|---------|----------|----------------|-------|
| 1 | Counting Inversions | Divide & Conquer (Merge Sort) | Θ(n log n) | O(n) |
| 2 | Majority Element | Decrease & Conquer (Boyer-Moore) | O(n) | O(1) |
| 3 | Rod Cutting | Dynamic Programming | O(n²) | O(n) |

---

## Repository Structure

```
DAA-Assignment/
├── q1_counting_inversions.c    # Question 1: Inversions via modified merge-sort
├── q2_majority_element.c       # Question 2: Boyer-Moore voting algorithm
├── q3_rod_cutting.c            # Question 3: Rod cutting (top-down + bottom-up DP)
├── presentation.html           # Interactive presentation for all 3 questions
└── README.md                   # This file
```

---

## Getting Started

No external dependencies. Any standard C compiler works.

```bash
# Clone the repo
git clone https://github.com/<your-username>/DAA-Assignment.git
cd DAA-Assignment

# Compile all three programs
gcc -O2 -o q1 q1_counting_inversions.c
gcc -O2 -o q2 q2_majority_element.c
gcc -O2 -o q3 q3_rod_cutting.c

# Run
./q1
./q2
./q3
```

Open `presentation.html` in any modern browser to view the interactive slides.

---

## Question 1 – Counting Inversions

**Problem:** An inversion is a pair `(i, j)` with `i < j` but `A[i] > A[j]`. Count all inversions efficiently.

### Algorithm Design

The algorithm modifies merge-sort. During every merge step, when an element from the **right** half is picked before all remaining elements of the **left** half, each of those remaining left-half elements forms a split inversion with the right element.

```
merge_count(A, left, mid, right):
    inversions = 0
    i = left,  j = mid+1,  k = left
    while i ≤ mid and j ≤ right:
        if A[i] ≤ A[j]:
            tmp[k++] = A[i++]
        else:
            inversions += (mid - i + 1)   ← all remaining left elements
            tmp[k++] = A[j++]
    copy remaining elements, write tmp back to A
    return inversions
```

### Recurrence & Complexity

```
T(n) = 2T(n/2) + Θ(n)

By Master Theorem (Case 2): T(n) = Θ(n log n)
```

Brute force comparison: Θ(n²)

### Tasks Covered

1. ✅ Algorithm design with merge-step inversion counting  
2. ✅ Full C implementation with comments  
3. ✅ Recurrence derived: `T(n) = 2T(n/2) + Θ(n)`  
4. ✅ Solved via Master Theorem → Θ(n log n)  
5. ✅ Experimental comparison table (DC vs brute force, n = 100 to 50,000)

---

## Question 2 – Finding the Majority Element

**Problem:** Find the element appearing more than ⌊n/2⌋ times, or report none exists.

### Algorithm Design (Boyer-Moore Voting)

**Pass 1 – Candidate Selection (Decrease & Conquer):**
```
candidate = A[0],  counter = 1
for i = 1 to n-1:
    if counter == 0:
        candidate = A[i],  counter = 1     ← reset: effective size shrinks
    elif A[i] == candidate:
        counter++
    else:
        counter--                           ← cancel: problem size -1
```

**Pass 2 – Verification:**
```
count occurrences of candidate in A
return candidate if count > n/2, else "no majority"
```

### Why Decrease & Conquer?

At every step, exactly one element is processed and `counter` changes by ±1 — the "effective problem size" (the unsettled vote gap) decreases by a constant. After `n` steps the algorithm terminates in O(n).

**Invariant:** If majority element M exists, its count (> n/2) exceeds all non-M elements (< n/2) combined. M's net lead cannot be fully cancelled; it always emerges as the final candidate.

### Complexity

| | Time | Space |
|---|---|---|
| Boyer-Moore | O(n) | O(1) |
| Brute Force | O(n²) | O(1) |

### Tasks Covered

1. ✅ Both passes designed and explained  
2. ✅ Full C implementation  
3. ✅ Decrease-by-constant argument and invariant proof  
4. ✅ Time O(n), Space O(1) derived  
5. ✅ 6 test cases: majority exists (4 cases) + no majority (2 cases)

---

## Question 3 – Rod Cutting

**Problem:** Given a rod of length `n` and price table `p[1..n]`, find the maximum revenue from any combination of cuts.

### Recurrence (Optimal Substructure)

```
r(0) = 0
r(n) = max { p[i] + r(n-i) }   for i = 1..n
```

`r(n)` = max revenue for a rod of length n. The first piece of length `i` earns `p[i]`; the remainder `n-i` is solved optimally via `r(n-i)`.

### Top-Down (Memoized Recursion)

```c
int rod_memo(p, n, memo):
    if n == 0: return 0
    if memo[n] != UNSOLVED: return memo[n]
    max_val = -INF
    for i = 1 to n:
        max_val = max(max_val, p[i] + rod_memo(p, n-i, memo))
    memo[n] = max_val
    return max_val
```

### Bottom-Up DP (Tabulation)

```c
r[0] = 0
for j = 1 to n:
    for i = 1 to j:
        if p[i] + r[j-i] > r[j]:
            r[j] = p[i] + r[j-i]
            s[j] = i          ← record first cut for reconstruction
```

### Cut Reconstruction

Follow the `s[]` table: `length = n; while length > 0: print s[length]; length -= s[length]`

### Complexity

| Approach | Time | Space |
|----------|------|-------|
| Naïve recursion | O(2ⁿ) | O(n) stack |
| Top-down memo | O(n²) | O(n) |
| Bottom-up DP | O(n²) | O(n) |

### Tasks Covered

1. ✅ Recurrence formulated with optimal substructure proof  
2. ✅ Both top-down and bottom-up implemented in C  
3. ✅ Cut reconstruction via `s[]` table  
4. ✅ Complexity analysis for all three approaches  
5. ✅ Experimental evaluation for n = 10, 20, 50, 100 with random prices

---

## Tech Stack

- **Language:** C (C99)
- **Compiler:** GCC with `-O2`
- **Presentation:** Single-file HTML with Tailwind CSS + vanilla JS

---

## Authors

DAA Assignment – Set 1
