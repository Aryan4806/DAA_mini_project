/*
 * ============================================================
 *  Question 3 – Rod Cutting Problem (Dynamic Programming)
 * ============================================================
 *
 *  Given a rod of length n and price table p[1..n], find the
 *  maximum revenue from cutting the rod into integer pieces.
 *
 *  This file implements:
 *    1. Recurrence formulation  r(n) = max over i of p[i] + r(n-i)
 *    2. Top-down (memoized recursion)
 *    3. Bottom-up DP
 *    4. Optimal cut reconstruction
 *    5. Experimental comparison with naïve recursion
 *
 *  Recurrence:
 *    r(0) = 0
 *    r(n) = max { p[i] + r(n-i) }  for i = 1..n
 *
 *  Time:  O(n²)  for both DP approaches
 *  Space: O(n)   for memoization table
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

#define NEG_INF   (-1)          /* Sentinel: not yet computed             */
#define MAX_N     200            /* Upper bound for experiments            */

/* ------------------------------------------------------------------ */
/*  TASK 1 – RECURRENCE FORMULATION                                    */
/* ------------------------------------------------------------------ */
/*
 *  Optimal Substructure:
 *    r(n) = maximum revenue for a rod of length n
 *
 *    r(0) = 0                                        (base case)
 *    r(n) = max_{1 ≤ i ≤ n} { p[i] + r(n - i) }    (recursive case)
 *
 *    The first cut of length i yields price p[i].
 *    The remaining piece of length (n-i) is then cut optimally,
 *    contributing r(n-i).  We try all possible first cuts.
 */

/* ------------------------------------------------------------------ */
/*  TASK 2a – NAÏVE RECURSION  (exponential – for comparison only)    */
/* ------------------------------------------------------------------ */

/*
 * rod_naive()
 * -----------
 * Straightforward implementation of the recurrence WITHOUT memoization.
 * Recomputes subproblems exponentially many times.
 * Time: O(2^n)  – used ONLY for small n in the timing experiment.
 */
int rod_naive(int *p, int n) {
    if (n == 0) return 0;
    int max_val = INT_MIN;
    for (int i = 1; i <= n; i++) {
        int val = p[i] + rod_naive(p, n - i);
        if (val > max_val) max_val = val;
    }
    return max_val;
}

/* ------------------------------------------------------------------ */
/*  TASK 2b – TOP-DOWN MEMOIZED RECURSION  O(n²)                      */
/* ------------------------------------------------------------------ */

/*
 * rod_memo_helper()
 * -----------------
 * Recursive function with a memoization table memo[0..n].
 * Each subproblem r(k) is solved at most once.
 */
int rod_memo_helper(int *p, int n, int *memo) {
    if (n == 0) return 0;
    if (memo[n] != NEG_INF) return memo[n];   /* Already solved */

    int max_val = INT_MIN;
    for (int i = 1; i <= n; i++) {
        int val = p[i] + rod_memo_helper(p, n - i, memo);
        if (val > max_val) max_val = val;
    }

    memo[n] = max_val;   /* Store result */
    return max_val;
}

/*
 * rod_top_down()
 * --------------
 * Public wrapper: initialises memo table, calls helper.
 *
 * Time:  O(n²) – each of the n+1 subproblems is solved once,
 *                each taking O(n) work in the loop.
 * Space: O(n)  – memo table + O(n) recursion stack
 */
int rod_top_down(int *p, int n) {
    int *memo = (int *)malloc((n + 1) * sizeof(int));
    for (int i = 0; i <= n; i++) memo[i] = NEG_INF;
    int result = rod_memo_helper(p, n, memo);
    free(memo);
    return result;
}

/* ------------------------------------------------------------------ */
/*  TASK 2c & 3 – BOTTOM-UP DP + CUT RECONSTRUCTION                   */
/* ------------------------------------------------------------------ */

/*
 * rod_bottom_up()
 * ---------------
 * Iteratively fills r[0..n] from smaller to larger subproblems.
 * Also fills s[1..n]: s[k] = optimal FIRST cut length for rod of k.
 *
 * After the call:
 *   r[n]  = maximum revenue
 *   s[k]  = first piece length in optimal solution for length k
 *
 * To reconstruct the full cutting strategy, follow the chain:
 *   length = n
 *   while length > 0: print s[length], length -= s[length]
 *
 * Time:  O(n²)  – double loop
 * Space: O(n)   – r[] and s[] tables
 */
void rod_bottom_up(int *p, int n, int *r, int *s) {
    r[0] = 0;   /* Base case: zero-length rod, zero revenue */

    for (int j = 1; j <= n; j++) {
        int max_val = INT_MIN;
        for (int i = 1; i <= j; i++) {
            /* Try first cut of length i, recurse on remainder j-i */
            if (p[i] + r[j - i] > max_val) {
                max_val = p[i] + r[j - i];
                s[j]    = i;             /* Record optimal first cut */
            }
        }
        r[j] = max_val;
    }
}

/*
 * print_cuts()
 * ------------
 * Reconstruct and display the optimal cutting strategy for length n
 * using the s[] table produced by rod_bottom_up().
 */
void print_cuts(int *s, int n) {
    printf("  Optimal cuts: ");
    int length = n;
    while (length > 0) {
        printf("%d", s[length]);
        length -= s[length];
        if (length > 0) printf(" + ");
    }
    printf("\n");
}

/* ------------------------------------------------------------------ */
/*  TASK 5 – EXPERIMENTAL EVALUATION                                   */
/* ------------------------------------------------------------------ */

/*
 * generate_price_table()
 * ----------------------
 * Generates a random price table p[1..n].
 * p[i] is a random value roughly proportional to i (realistic model).
 */
void generate_price_table(int *p, int n) {
    for (int i = 1; i <= n; i++)
        p[i] = i * (1 + rand() % 5);   /* base value ± random multiplier */
}

void run_experiment(void) {
    int sizes[] = {10, 20, 50, 100};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    printf("\n╔══════╦═════════════╦══════════════╦══════════════╦══════════════╗\n");
    printf("║  n   ║  Max Rev    ║  Naive (ms)  ║  TopDn (ms)  ║  BotUp (ms)  ║\n");
    printf("╠══════╬═════════════╬══════════════╬══════════════╬══════════════╣\n");

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        int *p = (int *)calloc(n + 1, sizeof(int));
        int *r = (int *)calloc(n + 1, sizeof(int));
        int *cuts = (int *)calloc(n + 1, sizeof(int));

        generate_price_table(p, n);

        /* --- Naïve recursion (only for n ≤ 20, exponential) --- */
        double naive_ms = -1;
        int naive_rev = -1;
        if (n <= 20) {
            clock_t t1 = clock();
            naive_rev = rod_naive(p, n);
            clock_t t2 = clock();
            naive_ms = (double)(t2 - t1) / CLOCKS_PER_SEC * 1000.0;
        }

        /* --- Top-down --- */
        clock_t t1 = clock();
        int td_rev = rod_top_down(p, n);
        clock_t t2 = clock();
        double td_ms = (double)(t2 - t1) / CLOCKS_PER_SEC * 1000.0;

        /* --- Bottom-up --- */
        t1 = clock();
        rod_bottom_up(p, n, r, cuts);
        t2 = clock();
        double bu_ms = (double)(t2 - t1) / CLOCKS_PER_SEC * 1000.0;

        if (naive_ms >= 0)
            printf("║ %4d ║ %11d ║ %12.4f ║ %12.4f ║ %12.4f ║\n",
                   n, r[n], naive_ms, td_ms, bu_ms);
        else
            printf("║ %4d ║ %11d ║ %12s ║ %12.4f ║ %12.4f ║\n",
                   n, r[n], "skipped", td_ms, bu_ms);

        free(p); free(r); free(cuts);
    }
    printf("╚══════╩═════════════╩══════════════╩══════════════╩══════════════╝\n");
    printf("  Note: naive recursion skipped for n > 20 (exponential time)\n\n");
}

/* ------------------------------------------------------------------ */
/*  MAIN                                                                */
/* ------------------------------------------------------------------ */

int main(void) {
    srand((unsigned)time(NULL));

    printf("=============================================================\n");
    printf("  Question 3: Rod Cutting Problem (Dynamic Programming)\n");
    printf("=============================================================\n");

    /* ---- Classic example from CLRS ---- */
    /*
     *  Length:  1   2   3   4   5   6   7   8   9   10
     *  Price:   1   5   8   9  10  17  17  20  24  30
     *  Optimal: cut of 2 + 6  → 5 + 17 = 22? No, let's compute.
     */
    int p_classic[11] = {0, 1, 5, 8, 9, 10, 17, 17, 20, 24, 30};
    int n_classic = 10;

    int r[MAX_N + 1], s[MAX_N + 1];
    rod_bottom_up(p_classic, n_classic, r, s);

    printf("\nClassic Example (CLRS prices):\n");
    printf("  Price table: ");
    for (int i = 1; i <= n_classic; i++)
        printf("p[%d]=%d%s", i, p_classic[i], i < n_classic ? ", " : "\n");

    printf("\n  n  | max revenue | first cut | optimal strategy\n");
    printf("  ---+-------------+-----------+-----------------\n");
    for (int k = 1; k <= n_classic; k++) {
        printf("  %2d | %11d |     %2d    | ", k, r[k], s[k]);
        int len = k;
        while (len > 0) { printf("%d", s[len]); len -= s[len]; if (len>0) printf("+"); }
        printf("\n");
    }

    /* ---- Full reconstruction for n=10 ---- */
    printf("\nDetailed optimal solution for n = %d:\n", n_classic);
    printf("  Maximum revenue: %d\n", r[n_classic]);
    print_cuts(s, n_classic);

    /* ---- Top-down vs Bottom-up agreement check ---- */
    int td = rod_top_down(p_classic, n_classic);
    printf("\nTop-down result: %d  |  Bottom-up result: %d  |  Match: %s\n",
           td, r[n_classic], td == r[n_classic] ? "YES ✓" : "NO ✗");

    /* ---- Task 5: Experiment ---- */
    printf("\n──────────────────────────────────────────────────────────\n");
    printf("  TASK 5 – Experimental Evaluation\n");
    printf("──────────────────────────────────────────────────────────\n");
    run_experiment();

    /*
     * Complexity Summary
     * ------------------
     * Both DP approaches: Time O(n²), Space O(n)
     * Naive recursion:    Time O(2^n), Space O(n) stack
     *
     * Optimal substructure: r(n) = max_{i=1..n} { p[i] + r(n-i) }
     * Overlapping subproblems: r(k) is needed for multiple lengths,
     *   making memoization / tabulation beneficial.
     */
    printf("Recurrence: r(n) = max_{1≤i≤n} { p[i] + r(n-i) }\n");
    printf("Time:       O(n²)  for both DP approaches\n");
    printf("Space:      O(n)   for the table\n");
    printf("Naive:      O(2^n) – exponential, impractical for n > 25\n\n");

    return 0;
}
