/*
 * ============================================================
 *  Question 2 – Finding the Majority Element (Decrease & Conquer)
 * ============================================================
 *
 *  A majority element appears MORE than floor(n/2) times.
 *  Implements:
 *    1. Boyer-Moore Voting Algorithm  -> O(n) time, O(1) space
 *    2. Brute-force finder            -> O(n^2)
 *    3. Correctness tests (exists / absent)
 *
 *  Decrease & Conquer insight:
 *    Each iteration processes one element, reducing the "unsettled"
 *    counter by exactly 1 (constant decrease).  After n steps, the
 *    invariant guarantees the majority element (if any) is the candidate.
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ------------------------------------------------------------------ */
/*  PASS 1 – find_candidate (Boyer-Moore voting)                        */
/* ------------------------------------------------------------------ */
int find_candidate(int *A, int n) {
    int candidate = A[0], counter = 1;
    for (int i = 1; i < n; i++) {
        if (counter == 0)       { candidate = A[i]; counter = 1; }
        else if (A[i] == candidate) counter++;
        else                        counter--;
    }
    return candidate;
}

/* ------------------------------------------------------------------ */
/*  PASS 2 – verify the candidate                                       */
/* ------------------------------------------------------------------ */
int verify_candidate(int *A, int n, int candidate) {
    int count = 0;
    for (int i = 0; i < n; i++)
        if (A[i] == candidate) count++;
    return count > n / 2;
}

/* Full algorithm: find + verify */
int majority_element(int *A, int n, int *result) {
    if (n == 0) return 0;
    int candidate = find_candidate(A, n);
    if (verify_candidate(A, n, candidate)) { *result = candidate; return 1; }
    return 0;
}

/* ------------------------------------------------------------------ */
/*  BRUTE FORCE – O(n^2) for comparison                                */
/* ------------------------------------------------------------------ */
int majority_brute(int *A, int n, int *result) {
    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) if (A[j] == A[i]) count++;
        if (count > n / 2) { *result = A[i]; return 1; }
    }
    return 0;
}

/* ------------------------------------------------------------------ */
/*  UTILITY                                                             */
/* ------------------------------------------------------------------ */
void print_array(int *A, int n) {
    printf("[ ");
    for (int i = 0; i < n; i++) printf("%d ", A[i]);
    printf("]\n");
}

/* ------------------------------------------------------------------ */
/*  TASK 5 – Correctness tests                                          */
/* ------------------------------------------------------------------ */
void run_tests(void) {
    struct { const char *label; int A[12]; int n; int has_maj; int expected; } tests[] = {
        { "3 appears 5/9 times",   {3,1,3,3,2,3,3,2,1}, 9, 1, 3  },
        { "All same (7, 5 times)", {7,7,7,7,7},          5, 1, 7  },
        { "No majority (1,2,3)",   {1,2,3,1,2,3,1,2,3},  9, 0, -1 },
        { "4 appears 3/5 times",   {4,2,4,1,4},          5, 1, 4  },
        { "Tie: 1 vs 2 (2 each)",  {1,2,1,2},            4, 0, -1 },
        { "Single element (42)",   {42},                  1, 1, 42 },
    };
    int num = 6, passed = 0;

    printf("\n%-40s %-14s %-14s %-8s\n",
           "Test Case", "BM Result", "Expected", "Status");
    printf("%-40s %-14s %-14s %-8s\n",
           "----------------------------------------",
           "--------------","--------------","--------");

    for (int t = 0; t < num; t++) {
        int result = 0;
        int found = majority_element((int*)tests[t].A, tests[t].n, &result);
        int ok = tests[t].has_maj ? (found && result == tests[t].expected) : (!found);

        char bm_str[20], exp_str[20];
        if (found) snprintf(bm_str,  20, "FOUND (%d)", result);
        else       snprintf(bm_str,  20, "NONE");
        if (tests[t].has_maj) snprintf(exp_str, 20, "FOUND (%d)", tests[t].expected);
        else                  snprintf(exp_str, 20, "NONE");

        printf("%-40s %-14s %-14s %-8s\n",
               tests[t].label, bm_str, exp_str, ok ? "PASS" : "FAIL");
        if (ok) passed++;
    }
    printf("\nTests passed: %d / %d\n\n", passed, num);
}

/* ------------------------------------------------------------------ */
/*  Experimental timing                                                 */
/* ------------------------------------------------------------------ */
void run_timing(void) {
    int sizes[] = {1000, 5000, 10000, 50000, 100000};
    int ns = 5;
    printf("%-12s %-14s %-14s\n", "n", "BM (us)", "Brute (ms)");
    printf("%-12s %-14s %-14s\n", "------------","------------------","------------------");

    for (int s = 0; s < ns; s++) {
        int n = sizes[s];
        int *A = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) A[i] = (i < (int)(0.6*n)) ? 99 : (rand() % 50);
        /* Shuffle */
        for (int i = n-1; i > 0; i--) {
            int j = rand()%(i+1), tmp=A[i]; A[i]=A[j]; A[j]=tmp;
        }

        int result;
        clock_t t1 = clock();
        majority_element(A, n, &result);
        clock_t t2 = clock();
        double bm_us = (double)(t2-t1)/CLOCKS_PER_SEC*1e6;

        if (n <= 10000) {
            t1 = clock();
            majority_brute(A, n, &result);
            t2 = clock();
            double bf_ms = (double)(t2-t1)/CLOCKS_PER_SEC*1000.0;
            printf("%-12d %-14.2f %-14.3f\n", n, bm_us, bf_ms);
        } else {
            printf("%-12d %-14.2f %-14s\n", n, bm_us, "skipped");
        }
        free(A);
    }
    printf("\n");
}

/* ------------------------------------------------------------------ */
/*  MAIN                                                                */
/* ------------------------------------------------------------------ */
int main(void) {
    srand((unsigned)time(NULL));

    printf("=============================================================\n");
    printf("  Question 2: Finding the Majority Element\n");
    printf("  Strategy: Boyer-Moore Voting (Decrease & Conquer)\n");
    printf("=============================================================\n");

    /* Step-by-step trace */
    int trace[] = {2, 2, 1, 1, 2, 2, 1, 2, 2};
    int n_trace = 9;
    printf("\nStep-by-step trace for: ");
    print_array(trace, n_trace);

    printf("\n  i | elem | candidate | counter | action\n");
    printf("  --+------+-----------+---------+------------------------\n");
    int cand = trace[0], ctr = 1;
    printf("  0 |  %2d  |    %2d     |    %d    | init\n", trace[0], cand, ctr);
    for (int i = 1; i < n_trace; i++) {
        const char *act;
        if (ctr == 0)              { cand = trace[i]; ctr = 1; act = "reset (new candidate)"; }
        else if (trace[i] == cand) { ctr++;                    act = "reinforce (+1)"; }
        else                       { ctr--;                    act = "cancel (-1)"; }
        printf("  %d |  %2d  |    %2d     |    %d    | %s\n",
               i, trace[i], cand, ctr, act);
    }
    int res, found;
    found = majority_element(trace, n_trace, &res);
    printf("\nPass 1 candidate: %d\n", cand);
    printf("Pass 2 verified:  %s\n\n", found ? "YES - majority confirmed" : "NO");

    /* Task 3 explanation */
    printf("------------------------------------------------------\n");
    printf("  TASK 3 - Invariant & Decrease-by-Constant Argument\n");
    printf("------------------------------------------------------\n");
    printf("  Problem size = n elements remaining to process.\n");
    printf("  At each step we process exactly 1 element -> size -= 1.\n");
    printf("  Invariant: if majority M exists, its net lead cannot\n");
    printf("  be entirely cancelled because |M occurrences| > n/2\n");
    printf("  while |non-M elements| < n/2, so M always wins Pass 1.\n\n");

    /* Task 5: tests */
    printf("------------------------------------------------------\n");
    printf("  TASK 5 - Correctness Tests\n");
    printf("------------------------------------------------------\n");
    run_tests();

    /* Timing */
    printf("------------------------------------------------------\n");
    printf("  Experimental Timing: Boyer-Moore vs Brute Force\n");
    printf("------------------------------------------------------\n");
    run_timing();

    printf("Time Complexity: O(n) - two linear passes\n");
    printf("Space Complexity: O(1) - candidate + counter only\n\n");

    return 0;
}
