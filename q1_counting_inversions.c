/*
 * ============================================================
 *  Question 1 – Counting Inversions (Divide & Conquer)
 * ============================================================
 *
 *  An inversion is a pair (i, j) with i < j but A[i] > A[j].
 *  This file implements:
 *    1. Merge-Sort based inversion counter  → O(n log n)
 *    2. Brute-force inversion counter        → O(n²)
 *    3. Experimental comparison of both
 *
 *  Recurrence: T(n) = 2T(n/2) + Θ(n)   →  T(n) = Θ(n log n)
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/*  MERGE-SORT BASED INVERSION COUNTING                                */
/* ------------------------------------------------------------------ */

/*
 * merge_count()
 * -------------
 * Merges two sorted halves A[left..mid] and A[mid+1..right] into
 * the temporary buffer tmp[], and counts every "split inversion":
 * whenever we pick an element from the RIGHT half over the left half,
 * all remaining elements in the left half form inversions with it.
 *
 * Returns: number of split inversions found during this merge.
 */
long long merge_count(int *A, int *tmp, int left, int mid, int right) {
    long long inversions = 0;
    int i = left;       /* pointer into left  sub-array */
    int j = mid + 1;   /* pointer into right sub-array */
    int k = left;       /* pointer into tmp             */

    while (i <= mid && j <= right) {
        if (A[i] <= A[j]) {
            /* Left element is smaller – no inversion with right */
            tmp[k++] = A[i++];
        } else {
            /*
             * A[j] < A[i]: every element A[i..mid] is greater than A[j],
             * so there are (mid - i + 1) inversions created here.
             */
            inversions += (mid - i + 1);
            tmp[k++] = A[j++];
        }
    }

    /* Copy any remaining elements */
    while (i <= mid)   tmp[k++] = A[i++];
    while (j <= right) tmp[k++] = A[j++];

    /* Write sorted result back to A */
    for (int x = left; x <= right; x++)
        A[x] = tmp[x];

    return inversions;
}

/*
 * sort_count()
 * ------------
 * Divide & conquer: recursively count inversions in left half,
 * right half, and across the split (merge step).
 */
long long sort_count(int *A, int *tmp, int left, int right) {
    if (left >= right) return 0;   /* Base case: single element, no inversion */

    int mid = (left + right) / 2;

    long long left_inv  = sort_count(A, tmp, left, mid);        /* Task 1a */
    long long right_inv = sort_count(A, tmp, mid + 1, right);   /* Task 1b */
    long long split_inv = merge_count(A, tmp, left, mid, right); /* Task 1c */

    return left_inv + right_inv + split_inv;
}

/*
 * count_inversions_dc()
 * ---------------------
 * Public wrapper. Works on a COPY of the input so the original
 * array is not modified.
 *
 * Returns: total inversion count.
 */
long long count_inversions_dc(int *A, int n) {
    int  *copy = (int *)malloc(n * sizeof(int));
    int  *tmp  = (int *)malloc(n * sizeof(int));
    memcpy(copy, A, n * sizeof(int));

    long long result = sort_count(copy, tmp, 0, n - 1);

    free(copy);
    free(tmp);
    return result;
}

/* ------------------------------------------------------------------ */
/*  BRUTE-FORCE INVERSION COUNTING  – Θ(n²)                           */
/* ------------------------------------------------------------------ */

/*
 * count_inversions_brute()
 * ------------------------
 * Checks every pair (i, j) with i < j to see if A[i] > A[j].
 * Simple but quadratic – used only for correctness verification
 * and experimental timing comparison.
 */
long long count_inversions_brute(int *A, int n) {
    long long inversions = 0;
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (A[i] > A[j])
                inversions++;
    return inversions;
}

/* ------------------------------------------------------------------ */
/*  UTILITY FUNCTIONS                                                   */
/* ------------------------------------------------------------------ */

/* Generate a random integer array of size n */
void generate_random(int *A, int n) {
    for (int i = 0; i < n; i++)
        A[i] = rand() % (10 * n);
}

/* Print array (only for small sizes) */
void print_array(int *A, int n) {
    printf("[ ");
    for (int i = 0; i < n; i++) printf("%d ", A[i]);
    printf("]\n");
}

/* ------------------------------------------------------------------ */
/*  TASK 5 – EXPERIMENTAL COMPARISON                                   */
/* ------------------------------------------------------------------ */

void run_experiment(void) {
    int sizes[] = {100, 500, 1000, 5000, 10000, 50000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║         EXPERIMENTAL COMPARISON: DC vs BRUTE FORCE          ║\n");
    printf("╠══════════╦══════════════╦══════════════╦═════════════════════╣\n");
    printf("║    n     ║  DC (ms)     ║  Brute (ms)  ║    Inversions       ║\n");
    printf("╠══════════╬══════════════╬══════════════╬═════════════════════╣\n");

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        int *A = (int *)malloc(n * sizeof(int));
        int *B = (int *)malloc(n * sizeof(int));

        generate_random(A, n);
        memcpy(B, A, n * sizeof(int));

        /* --- Time Divide & Conquer --- */
        clock_t t1 = clock();
        long long dc_inv = count_inversions_dc(A, n);
        clock_t t2 = clock();
        double dc_ms = (double)(t2 - t1) / CLOCKS_PER_SEC * 1000.0;

        /* --- Time Brute Force (skip for very large n) --- */
        double bf_ms = -1;
        long long bf_inv = -1;
        if (n <= 10000) {
            t1 = clock();
            bf_inv = count_inversions_brute(B, n);
            t2 = clock();
            bf_ms = (double)(t2 - t1) / CLOCKS_PER_SEC * 1000.0;
        }

        if (bf_ms >= 0)
            printf("║ %8d ║ %12.3f ║ %12.3f ║ %19lld ║\n",
                   n, dc_ms, bf_ms, dc_inv);
        else
            printf("║ %8d ║ %12.3f ║ %12s ║ %19lld ║\n",
                   n, dc_ms, "skipped", dc_inv);

        free(A);
        free(B);
    }
    printf("╚══════════╩══════════════╩══════════════╩═════════════════════╝\n");
    printf("  Note: brute-force skipped for n > 10,000 (impractical)\n\n");
}

/* ------------------------------------------------------------------ */
/*  MAIN – DEMO + CORRECTNESS CHECK + EXPERIMENT                       */
/* ------------------------------------------------------------------ */

int main(void) {
    srand((unsigned)time(NULL));

    printf("=============================================================\n");
    printf("  Question 1: Counting Inversions – Divide & Conquer\n");
    printf("=============================================================\n");

    /* --- Small demo for manual verification --- */
    int demo[] = {6, 5, 4, 3, 2, 1};   /* fully reversed: n*(n-1)/2 = 15 */
    int n_demo = 6;

    printf("\nDemo array: ");
    print_array(demo, n_demo);

    long long dc_result    = count_inversions_dc(demo, n_demo);
    long long brute_result = count_inversions_brute(demo, n_demo);

    printf("Inversions (Divide & Conquer): %lld\n", dc_result);
    printf("Inversions (Brute Force):      %lld\n", brute_result);
    printf("Results match: %s\n", dc_result == brute_result ? "YES ✓" : "NO ✗");

    /* --- Already-sorted (0 inversions) --- */
    int sorted[] = {1, 2, 3, 4, 5};
    printf("\nSorted array: ");
    print_array(sorted, 5);
    printf("Inversions: %lld (expected 0)\n",
           count_inversions_dc(sorted, 5));

    /* --- Random mid-size check --- */
    int mid[8];
    generate_random(mid, 8);
    printf("\nRandom array: ");
    print_array(mid, 8);
    long long a = count_inversions_dc(mid, 8);
    long long b = count_inversions_brute(mid, 8);
    printf("DC=%lld  Brute=%lld  Match=%s\n", a, b, a==b?"YES ✓":"NO ✗");

    /* --- Task 5: Experimental timing comparison --- */
    run_experiment();

    /*
     * Complexity Summary
     * ------------------
     * Recurrence:  T(n) = 2T(n/2) + Θ(n)
     * By Master Theorem (Case 2): T(n) = Θ(n log n)
     *
     * Brute force: Θ(n²)
     *
     * Space complexity (DC): O(n) auxiliary for the merge buffer.
     */
    printf("Recurrence: T(n) = 2T(n/2) + Θ(n)  →  T(n) = Θ(n log n)\n");
    printf("Brute force:                             T(n) = Θ(n²)\n\n");

    return 0;
}
