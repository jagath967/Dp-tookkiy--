/*
 * ============================================================
 *         DYNAMIC PROGRAMMING TOOLKIT — ACADEMIC PROJECT
 * ============================================================
 *
 * Title      : Dynamic Programming Toolkit in C++
 * Student    : K.Hari Shankar(AP24110011263)
 * Student    : Ch.Jagath Kamalesh(AP24110011312)
 * Student    : Prava Lalith Surya(AP24110011214)
 * Student    : Bommisetty Shanmukha(AP24110011317)
 * Section    : 'S'
 * Course     : B.Tech Computer Science & Engineering
 * Subject    : Data Structures and Algorithms / Design & Analysis of Algorithms
 * Language   : C++ (C++11 or later)
 *
 * ──────────────────────────────────────────────────────────
 * OBJECTIVE:
 *   To design and implement a comprehensive, menu-driven toolkit
 *   that demonstrates the core principles of Dynamic Programming
 *   through eight classical problems. Each problem is solved using
 *   both a naive/recursive approach (to highlight inefficiency) and
 *   an optimised DP approach (memoization or tabulation), with the
 *   DP table printed for learning purposes.
 *
 * ──────────────────────────────────────────────────────────
 * CONCEPTS USED:
 *   1. Optimal Substructure   — A problem has optimal substructure
 *      if its optimal solution can be constructed from optimal
 *      solutions of its sub-problems.
 *   2. Overlapping Sub-problems — The same sub-problems are solved
 *      multiple times in a naive recursive solution; DP stores them.
 *   3. Memoization (Top-Down)  — Recursion + caching of results.
 *   4. Tabulation  (Bottom-Up) — Iterative filling of a DP table.
 *   5. Recurrence Relations    — Mathematical formulas that define
 *      how each state depends on smaller states.
 *
 * ──────────────────────────────────────────────────────────
 * PROBLEMS COVERED:
 *   1.  Fibonacci              (Memoization + Tabulation)
 *   2.  0/1 Knapsack
 *   3.  Longest Common Subsequence (LCS)
 *   4.  Longest Increasing Subsequence (LIS)
 *   5.  Matrix Chain Multiplication
 *   6.  Coin Change — Minimum Coins
 *   7.  Coin Change — Number of Ways
 *   8.  Edit Distance (Levenshtein)
 *   9.  Rod Cutting
 *
 * ──────────────────────────────────────────────────────────
 * APPLICATIONS OF DYNAMIC PROGRAMMING:
 *   • Bioinformatics: DNA sequence alignment (LCS / Edit Distance)
 *   • Finance:        Portfolio optimisation (Knapsack)
 *   • Compilers:      Optimal code generation (Matrix Chain)
 *   • Networks:       Shortest path problems (Bellman-Ford)
 *   • NLP:            Spell-checkers (Edit Distance)
 *   • Game theory:    Optimal play strategies
 *   • Robotics:       Path planning with constraints
 *
 * ──────────────────────────────────────────────────────────
 * HOW TO COMPILE & RUN:
 *   g++ -std=c++11 -o dp_toolkit dp_toolkit.cpp
 *   ./dp_toolkit          (Linux / macOS)
 *   dp_toolkit.exe        (Windows)
 *
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>
#include <iomanip>
#include <map>
#include <functional>

using namespace std;

// ============================================================
//  UTILITY HELPERS
// ============================================================

/* Clears the console in a cross-platform way */
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Prints a horizontal divider line */
void printLine(char ch = '=', int len = 60) {
    cout << string(len, ch) << "\n";
}

/* Prints a section header */
void printHeader(const string& title) {
    cout << "\n";
    printLine('=');
    cout << "  " << title << "\n";
    printLine('=');
}

/* Pauses execution until the user presses Enter */
void pauseForUser() {
    cout << "\n[Press ENTER to return to menu...]";
    cin.ignore(1000, '\n');
    cin.get();
}

/* Validates that an integer is within [lo, hi] */
bool validateInt(int val, int lo, int hi) {
    return val >= lo && val <= hi;
}

/* Reads a positive integer with a prompt; keeps asking on bad input */
int readPositiveInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val > 0) return val;
        cout << "  [!] Invalid input. Please enter a positive integer.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

/* Reads a non-negative integer */
int readNonNegInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= 0) return val;
        cout << "  [!] Invalid input. Please enter a non-negative integer.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// ============================================================
//  PROBLEM 1: FIBONACCI SEQUENCE
//  Recurrence: F(n) = F(n-1) + F(n-2),  F(0)=0, F(1)=1
//  Overlapping sub-problems: F(n-2) is computed repeatedly in
//  naive recursion. DP avoids this by caching / using a table.
//  Optimal substructure: Each Fibonacci number is the sum of
//  the two preceding optimal solutions.
// ============================================================

/* Naive recursive Fibonacci — exponential O(2^n) */
long long fibRecursive(int n) {
    if (n <= 1) return n;
    return fibRecursive(n - 1) + fibRecursive(n - 2);
}

/* Memoization (Top-Down DP) — O(n) time, O(n) space */
long long fibMemo(int n, map<int, long long>& memo) {
    if (n <= 1) return n;
    if (memo.count(n)) return memo[n];          // Cache hit
    memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
    return memo[n];
}

/* Tabulation (Bottom-Up DP) — O(n) time, O(n) space */
long long fibTabulation(int n, vector<long long>& table) {
    table[0] = 0;
    if (n == 0) return 0;
    table[1] = 1;
    for (int i = 2; i <= n; i++)
        table[i] = table[i - 1] + table[i - 2];
    return table[n];
}

void runFibonacci() {
    printHeader("PROBLEM 1: FIBONACCI SEQUENCE");

    cout << "\n  Real-world context: Fibonacci numbers appear in financial\n"
         << "  market analysis, nature patterns, and computer algorithms.\n\n";

    cout << "  Recurrence Relation : F(n) = F(n-1) + F(n-2)\n"
         << "  Base Cases          : F(0) = 0,  F(1) = 1\n"
         << "  Time  Complexity    : Recursive O(2^n) | DP O(n)\n"
         << "  Space Complexity    : Recursive O(n)   | DP O(n)\n";
    printLine('-', 60);

    int n = readNonNegInt("\n  Enter n (0 – 40): ");
    while (!validateInt(n, 0, 40)) {
        cout << "  [!] Please enter a value between 0 and 40.\n";
        n = readNonNegInt("  Enter n (0 – 40): ");
    }

    /* Recursive (only safe for small n) */
    cout << "\n  --- Naive Recursive ---\n";
    if (n <= 20) {
        cout << "  F(" << n << ") = " << fibRecursive(n) << "\n";
    } else {
        cout << "  (Skipped for n > 20 — too slow with naive recursion)\n";
    }

    /* Memoization */
    map<int, long long> memo;
    long long memoResult = fibMemo(n, memo);
    cout << "\n  --- Memoization (Top-Down DP) ---\n";
    cout << "  F(" << n << ") = " << memoResult << "\n";

    /* Tabulation */
    vector<long long> table(n + 1, 0);
    long long tabResult = fibTabulation(n, table);
    cout << "\n  --- Tabulation (Bottom-Up DP) ---\n";
    cout << "  F(" << n << ") = " << tabResult << "\n";

    /* Print DP table */
    cout << "\n  DP Table (tabulation):\n  ";
    printLine('-', 56);
    cout << "  ";
    for (int i = 0; i <= n; i++) cout << setw(5) << "F(" + to_string(i) + ")";
    cout << "\n  ";
    for (int i = 0; i <= n; i++) cout << setw(5) << table[i];
    cout << "\n";

    pauseForUser();
}

// ============================================================
//  PROBLEM 2: 0/1 KNAPSACK PROBLEM
//  Given n items each with weight w[i] and value v[i], and a
//  knapsack of capacity W, maximise the total value without
//  exceeding W. Each item is either taken (1) or not (0).
//
//  Recurrence:
//    dp[i][w] = max(dp[i-1][w],
//                   v[i] + dp[i-1][w - w[i]])   if w[i] <= w
//             = dp[i-1][w]                        otherwise
//
//  Optimal substructure: The best solution for i items and
//  capacity w is built from solutions for i-1 items.
//  Overlapping sub-problems: Same (i, w) pairs recomputed.
// ============================================================

void runKnapsack() {
    printHeader("PROBLEM 2: 0/1 KNAPSACK");

    cout << "\n  Real-world context: A thief can carry at most W kg in a\n"
         << "  knapsack. He wants to maximise the dollar value of items\n"
         << "  stolen. Each item can only be taken once (0/1 choice).\n\n";

    cout << "  Recurrence  : dp[i][w] = max(dp[i-1][w], v[i-1] + dp[i-1][w-w[i-1]])\n"
         << "  Time  Complexity : O(n * W)\n"
         << "  Space Complexity : O(n * W)\n";
    printLine('-', 60);

    int n = readPositiveInt("\n  Enter number of items: ");
    int W = readPositiveInt("  Enter knapsack capacity (W): ");

    vector<int> weight(n), value(n);
    cout << "\n  Enter weight and value for each item:\n";
    for (int i = 0; i < n; i++) {
        cout << "    Item " << (i + 1) << " — weight: ";
        cin >> weight[i];
        cout << "    Item " << (i + 1) << " — value : ";
        cin >> value[i];
    }

    /* Build DP table: dp[i][w] = max value using first i items with capacity w */
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            /* Option 1: Skip item i */
            dp[i][w] = dp[i - 1][w];
            /* Option 2: Include item i (only if it fits) */
            if (weight[i - 1] <= w)
                dp[i][w] = max(dp[i][w], value[i - 1] + dp[i - 1][w - weight[i - 1]]);
        }
    }

    cout << "\n  Maximum value achievable: " << dp[n][W] << "\n";

    /* Trace back the chosen items */
    cout << "\n  Items selected:\n";
    int w = W;
    for (int i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            cout << "    → Item " << i
                 << "  (weight=" << weight[i - 1]
                 << ", value="  << value[i - 1] << ")\n";
            w -= weight[i - 1];
        }
    }

    /* Print DP table (capped for readability) */
    cout << "\n  DP Table dp[item][capacity]  (rows=items, cols=capacity 0.." << W << "):\n";
    printLine('-', 60);
    cout << "  " << setw(6) << " ";
    for (int c = 0; c <= min(W, 15); c++) cout << setw(4) << c;
    if (W > 15) cout << "  ...";
    cout << "\n";
    for (int i = 0; i <= n; i++) {
        cout << "  i=" << setw(3) << i << " |";
        for (int c = 0; c <= min(W, 15); c++) cout << setw(4) << dp[i][c];
        if (W > 15) cout << "  ...";
        cout << "\n";
    }

    pauseForUser();
}

// ============================================================
//  PROBLEM 3: LONGEST COMMON SUBSEQUENCE (LCS)
//  Given two strings X and Y, find the length of their longest
//  common subsequence (characters need not be contiguous).
//
//  Recurrence:
//    dp[i][j] = dp[i-1][j-1] + 1             if X[i-1]==Y[j-1]
//             = max(dp[i-1][j], dp[i][j-1])  otherwise
//
//  Overlapping sub-problems: dp[i-1][j] and dp[i][j-1] are
//  needed for multiple (i,j) pairs.
// ============================================================

void runLCS() {
    printHeader("PROBLEM 3: LONGEST COMMON SUBSEQUENCE (LCS)");

    cout << "\n  Real-world context: Used in diff tools (git diff), DNA\n"
         << "  sequence alignment, and file comparison utilities.\n\n";

    cout << "  Recurrence  : dp[i][j] = dp[i-1][j-1]+1  if X[i]==Y[j]\n"
         << "                         = max(dp[i-1][j], dp[i][j-1]) otherwise\n"
         << "  Time  Complexity : O(m * n)\n"
         << "  Space Complexity : O(m * n)\n";
    printLine('-', 60);

    string X, Y;
    cout << "\n  Enter first  string: "; cin >> X;
    cout << "  Enter second string: "; cin >> Y;

    int m = X.size(), n = Y.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    /* Fill DP table */
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }

    cout << "\n  LCS Length: " << dp[m][n] << "\n";

    /* Back-track to reconstruct the LCS string */
    string lcs = "";
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1]) {
            lcs = X[i - 1] + lcs;
            i--; j--;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    cout << "  LCS String: \"" << lcs << "\"\n";

    /* Print DP table (capped for readability) */
    int showM = min(m, 12), showN = min(n, 12);
    cout << "\n  DP Table (rows=" << X.substr(0, showM)
         << ", cols=" << Y.substr(0, showN) << "):\n";
    printLine('-', 60);
    cout << "      ";
    cout << setw(3) << " ";
    for (int j2 = 1; j2 <= showN; j2++) cout << setw(3) << Y[j2 - 1];
    cout << "\n";
    for (int i2 = 0; i2 <= showM; i2++) {
        if (i2 == 0) cout << "    " << setw(3) << " ";
        else         cout << "  " << X[i2 - 1] << " " << setw(3) << " ";
        for (int j2 = 0; j2 <= showN; j2++) cout << setw(3) << dp[i2][j2];
        cout << "\n";
    }
    if (m > 12 || n > 12) cout << "  (Table truncated for display)\n";

    pauseForUser();
}

// ============================================================
//  PROBLEM 4: LONGEST INCREASING SUBSEQUENCE (LIS)
//  Given an array arr[], find the length of the longest
//  subsequence where every element is strictly greater than
//  the previous one.
//
//  Recurrence (O(n^2) DP):
//    dp[i] = 1 + max{ dp[j] : j < i and arr[j] < arr[i] }
//
//  Overlapping sub-problems: dp[j] values reused many times.
//  Optimal substructure: LIS ending at i is built on LIS
//  ending at some j < i.
// ============================================================

void runLIS() {
    printHeader("PROBLEM 4: LONGEST INCREASING SUBSEQUENCE (LIS)");

    cout << "\n  Real-world context: Stock price trend detection,\n"
         << "  patience sorting, and analysing data streams.\n\n";

    cout << "  Recurrence  : dp[i] = 1 + max(dp[j]) for j<i, arr[j]<arr[i]\n"
         << "  Time  Complexity : O(n^2)  [O(n log n) with binary search]\n"
         << "  Space Complexity : O(n)\n";
    printLine('-', 60);

    int n = readPositiveInt("\n  Enter number of elements: ");
    vector<int> arr(n);
    cout << "  Enter elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    vector<int> dp(n, 1);      // dp[i] = LIS length ending at index i
    vector<int> parent(n, -1); // For back-tracking

    int maxLen = 1, endIdx = 0;

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (arr[j] < arr[i] && dp[j] + 1 > dp[i]) {
                dp[i] = dp[j] + 1;
                parent[i] = j;
            }
        }
        if (dp[i] > maxLen) {
            maxLen = dp[i];
            endIdx = i;
        }
    }

    cout << "\n  LIS Length: " << maxLen << "\n";

    /* Reconstruct LIS */
    vector<int> lis;
    for (int idx = endIdx; idx >= 0; idx = parent[idx]) {
        lis.push_back(arr[idx]);
        if (parent[idx] == -1) break;
    }
    reverse(lis.begin(), lis.end());

    cout << "  LIS        : ";
    for (int x : lis) cout << x << " ";
    cout << "\n";

    /* Print dp array */
    cout << "\n  DP Array:\n  Index : ";
    for (int i = 0; i < n; i++) cout << setw(4) << i;
    cout << "\n  arr[] : ";
    for (int i = 0; i < n; i++) cout << setw(4) << arr[i];
    cout << "\n  dp[]  : ";
    for (int i = 0; i < n; i++) cout << setw(4) << dp[i];
    cout << "\n";

    pauseForUser();
}

// ============================================================
//  PROBLEM 5: MATRIX CHAIN MULTIPLICATION (MCM)
//  Given a chain of matrices A1, A2, ..., An, find the
//  minimum number of scalar multiplications needed to
//  compute their product.
//
//  Recurrence:
//    dp[i][j] = min over k in [i, j-1] of:
//               dp[i][k] + dp[k+1][j] + p[i-1]*p[k]*p[j]
//    dp[i][i] = 0  (single matrix, no cost)
//
//  Optimal substructure: The optimal split for A[i..j] uses
//  optimal solutions for A[i..k] and A[k+1..j].
// ============================================================

void runMCM() {
    printHeader("PROBLEM 5: MATRIX CHAIN MULTIPLICATION");

    cout << "\n  Real-world context: Compilers optimise matrix operations\n"
         << "  in graphics pipelines and neural network training.\n\n";

    cout << "  Recurrence  : dp[i][j] = min{ dp[i][k]+dp[k+1][j]+p[i-1]*p[k]*p[j] }\n"
         << "  Time  Complexity : O(n^3)\n"
         << "  Space Complexity : O(n^2)\n";
    printLine('-', 60);

    int n = readPositiveInt("\n  Enter number of matrices: ");
    vector<int> p(n + 1);  // p[i-1] x p[i] are dimensions of matrix i

    cout << "  Enter dimensions (you need " << (n + 1) << " values):\n";
    cout << "  (Matrix i has dimensions p[i-1] x p[i])\n";
    for (int i = 0; i <= n; i++) {
        cout << "  p[" << i << "]: ";
        cin >> p[i];
    }

    /* dp[i][j] = min cost to multiply matrices i through j */
    vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, 0));
    /* split[i][j] = optimal split point */
    vector<vector<int>> split(n + 1, vector<int>(n + 1, 0));

    /* Fill for increasing chain lengths */
    for (int len = 2; len <= n; len++) {              // chain length
        for (int i = 1; i <= n - len + 1; i++) {      // starting matrix
            int j = i + len - 1;                       // ending matrix
            dp[i][j] = LLONG_MAX;
            for (int k = i; k < j; k++) {              // split point
                long long cost = dp[i][k] + dp[k + 1][j]
                                 + (long long)p[i - 1] * p[k] * p[j];
                if (cost < dp[i][j]) {
                    dp[i][j] = cost;
                    split[i][j] = k;
                }
            }
        }
    }

    cout << "\n  Minimum scalar multiplications: " << dp[1][n] << "\n";

    /* Print optimal parenthesization using split table */
    function<string(int, int)> parenthesize = [&](int i, int j) -> string {
        if (i == j) return "A" + to_string(i);
        return "(" + parenthesize(i, split[i][j])
                   + " × "
                   + parenthesize(split[i][j] + 1, j) + ")";
    };
    cout << "  Optimal parenthesization: " << parenthesize(1, n) << "\n";

    /* Print cost table */
    cout << "\n  Cost Table dp[i][j]:\n";
    printLine('-', 60);
    cout << "    ";
    for (int j2 = 1; j2 <= n; j2++) cout << setw(10) << j2;
    cout << "\n";
    for (int i2 = 1; i2 <= n; i2++) {
        cout << setw(3) << i2 << " ";
        for (int j2 = 1; j2 <= n; j2++) {
            if (dp[i2][j2] == 0 && i2 != j2)
                cout << setw(10) << "-";
            else
                cout << setw(10) << dp[i2][j2];
        }
        cout << "\n";
    }

    pauseForUser();
}

// ============================================================
//  PROBLEM 6: COIN CHANGE — MINIMUM COINS
//  Given coin denominations and an amount, find the minimum
//  number of coins needed to make that amount.
//
//  Recurrence:
//    dp[i] = min{ dp[i - coin[j]] + 1 } for each coin j ≤ i
//    dp[0] = 0
//
//  Optimal substructure: Min coins for amount i is 1 + min
//  coins for (i - coin_used).
// ============================================================

void runCoinChangeMin() {
    printHeader("PROBLEM 6A: COIN CHANGE — MINIMUM COINS");

    cout << "\n  Real-world context: ATM cash dispensing, vending machines,\n"
         << "  and currency exchange systems.\n\n";

    cout << "  Recurrence  : dp[i] = min{ 1 + dp[i - coin[j]] } for coin[j] <= i\n"
         << "  Time  Complexity : O(amount * n)\n"
         << "  Space Complexity : O(amount)\n";
    printLine('-', 60);

    int n = readPositiveInt("\n  Enter number of coin denominations: ");
    vector<int> coins(n);
    cout << "  Enter denominations: ";
    for (int i = 0; i < n; i++) cin >> coins[i];

    int amount = readNonNegInt("  Enter target amount: ");

    const int INF = INT_MAX / 2;
    vector<int> dp(amount + 1, INF);
    vector<int> lastCoin(amount + 1, -1);
    dp[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int coin : coins) {
            if (coin <= i && dp[i - coin] + 1 < dp[i]) {
                dp[i] = dp[i - coin] + 1;
                lastCoin[i] = coin;
            }
        }
    }

    if (dp[amount] == INF) {
        cout << "\n  [!] It is IMPOSSIBLE to make amount " << amount
             << " with the given coins.\n";
    } else {
        cout << "\n  Minimum coins needed: " << dp[amount] << "\n";
        cout << "  Coins used         : ";
        int rem = amount;
        while (rem > 0) {
            cout << lastCoin[rem] << " ";
            rem -= lastCoin[rem];
        }
        cout << "\n";

        /* Print dp array (show first 20 values) */
        int show = min(amount, 20);
        cout << "\n  DP Array (amount 0 to " << show << "):\n";
        cout << "  Amount: ";
        for (int i = 0; i <= show; i++) cout << setw(4) << i;
        cout << "\n  MinCoin:";
        for (int i = 0; i <= show; i++)
            cout << setw(4) << (dp[i] == INF ? -1 : dp[i]);
        cout << "\n";
        if (amount > 20) cout << "  (Truncated for display)\n";
    }

    pauseForUser();
}

// ============================================================
//  PROBLEM 7: COIN CHANGE — NUMBER OF WAYS
//  Count distinct ways to make 'amount' using given coins
//  (unlimited supply of each denomination).
//
//  Recurrence:
//    dp[i] += dp[i - coin[j]]   for each coin[j] <= i
//    dp[0] = 1  (one way to make 0: use no coins)
//
//  This is an unbounded knapsack variant.
// ============================================================

void runCoinChangeWays() {
    printHeader("PROBLEM 6B: COIN CHANGE — NUMBER OF WAYS");

    cout << "\n  Real-world context: Counting distinct ways to break a note\n"
         << "  into smaller denominations (e.g., $10 into $1, $2, $5).\n\n";

    cout << "  Recurrence  : dp[i] += dp[i - coin[j]] for each valid coin\n"
         << "  Time  Complexity : O(amount * n)\n"
         << "  Space Complexity : O(amount)\n";
    printLine('-', 60);

    int n = readPositiveInt("\n  Enter number of coin denominations: ");
    vector<int> coins(n);
    cout << "  Enter denominations: ";
    for (int i = 0; i < n; i++) cin >> coins[i];

    int amount = readNonNegInt("  Enter target amount: ");

    vector<long long> dp(amount + 1, 0);
    dp[0] = 1;  // Base case: one way to make 0

    /* Outer loop over coins avoids counting permutations twice */
    for (int coin : coins) {
        for (int i = coin; i <= amount; i++) {
            dp[i] += dp[i - coin];
        }
    }

    cout << "\n  Number of ways to make " << amount << " : " << dp[amount] << "\n";

    /* Print dp table */
    int show = min(amount, 20);
    cout << "\n  DP Array (amount 0 to " << show << "):\n";
    cout << "  Amount: ";
    for (int i = 0; i <= show; i++) cout << setw(5) << i;
    cout << "\n  Ways  : ";
    for (int i = 0; i <= show; i++) cout << setw(5) << dp[i];
    cout << "\n";
    if (amount > 20) cout << "  (Truncated for display)\n";

    pauseForUser();
}

// ============================================================
//  PROBLEM 8: EDIT DISTANCE (LEVENSHTEIN DISTANCE)
//  Find the minimum number of operations (insert, delete,
//  replace) to convert string A into string B.
//
//  Recurrence:
//    dp[i][j] = dp[i-1][j-1]                      if A[i]==B[j]
//             = 1 + min(dp[i-1][j],                (delete)
//                       dp[i][j-1],                (insert)
//                       dp[i-1][j-1])              (replace)
//
//  Optimal substructure: Min edits for A[1..i] → B[1..j]
//  depends on sub-problems for shorter prefixes.
// ============================================================

void runEditDistance() {
    printHeader("PROBLEM 7: EDIT DISTANCE (LEVENSHTEIN DISTANCE)");

    cout << "\n  Real-world context: Spell-checkers, autocorrect, DNA\n"
         << "  mutation analysis, plagiarism detection.\n\n";

    cout << "  Recurrence  : dp[i][j] = dp[i-1][j-1]  if chars match\n"
         << "                           1 + min(del, ins, rep) otherwise\n"
         << "  Time  Complexity : O(m * n)\n"
         << "  Space Complexity : O(m * n)\n";
    printLine('-', 60);

    string A, B;
    cout << "\n  Enter source string: "; cin >> A;
    cout << "  Enter target string: "; cin >> B;

    int m = A.size(), n = B.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    /* Base cases */
    for (int i = 0; i <= m; i++) dp[i][0] = i;  // Delete all chars of A
    for (int j = 0; j <= n; j++) dp[0][j] = j;  // Insert all chars of B

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (A[i - 1] == B[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];           // No operation needed
            } else {
                dp[i][j] = 1 + min({ dp[i - 1][j],     // Delete from A
                                     dp[i][j - 1],      // Insert into A
                                     dp[i - 1][j - 1]   // Replace in A
                                   });
            }
        }
    }

    cout << "\n  Edit Distance from \"" << A << "\" to \"" << B
         << "\": " << dp[m][n] << "\n";

    /* Trace operations */
    cout << "\n  Operations:\n";
    int i = m, j = n;
    vector<string> ops;
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && A[i - 1] == B[j - 1]) {
            i--; j--;
        } else if (i > 0 && j > 0 && dp[i][j] == dp[i - 1][j - 1] + 1) {
            ops.push_back("  Replace '" + string(1, A[i - 1]) + "' → '" + string(1, B[j - 1]) + "'");
            i--; j--;
        } else if (j > 0 && dp[i][j] == dp[i][j - 1] + 1) {
            ops.push_back("  Insert  '" + string(1, B[j - 1]) + "'");
            j--;
        } else {
            ops.push_back("  Delete  '" + string(1, A[i - 1]) + "'");
            i--;
        }
    }
    reverse(ops.begin(), ops.end());
    for (const string& op : ops) cout << op << "\n";

    /* Print DP table (truncated) */
    int showM = min(m, 10), showN = min(n, 10);
    cout << "\n  DP Table (rows=" << A.substr(0, showM)
         << ", cols=" << B.substr(0, showN) << "):\n";
    printLine('-', 60);
    cout << "      ";
    cout << setw(4) << " ";
    for (int j2 = 1; j2 <= showN; j2++) cout << setw(4) << B[j2 - 1];
    cout << "\n";
    for (int i2 = 0; i2 <= showM; i2++) {
        if (i2 == 0) cout << "    " << setw(4) << " ";
        else         cout << "  " << A[i2 - 1] << " " << setw(4) << " ";
        for (int j2 = 0; j2 <= showN; j2++) cout << setw(4) << dp[i2][j2];
        cout << "\n";
    }
    if (m > 10 || n > 10) cout << "  (Table truncated for display)\n";

    pauseForUser();
}

// ============================================================
//  PROBLEM 9: ROD CUTTING PROBLEM
//  Given a rod of length n and a table of prices for each
//  piece length, find the maximum revenue obtainable by
//  cutting the rod and selling the pieces.
//
//  Recurrence:
//    dp[i] = max{ price[j] + dp[i - j] }  for j = 1..i
//    dp[0] = 0
//
//  This is an unbounded knapsack variant where the "weight"
//  equals the "value index" (piece length).
// ============================================================

void runRodCutting() {
    printHeader("PROBLEM 8: ROD CUTTING PROBLEM");

    cout << "\n  Real-world context: A factory buys steel rods and resells\n"
         << "  them in pieces. Different lengths fetch different prices.\n"
         << "  Goal: maximise revenue from a rod of length n.\n\n";

    cout << "  Recurrence  : dp[i] = max{ price[j] + dp[i-j] } for j in 1..i\n"
         << "  Time  Complexity : O(n^2)\n"
         << "  Space Complexity : O(n)\n";
    printLine('-', 60);

    int n = readPositiveInt("\n  Enter rod length: ");
    vector<int> price(n + 1);
    cout << "  Enter price for each piece length (1 to " << n << "):\n";
    for (int i = 1; i <= n; i++) {
        cout << "    price[" << i << "]: ";
        cin >> price[i];
    }

    vector<int> dp(n + 1, 0);       // dp[i] = max revenue for rod of length i
    vector<int> firstCut(n + 1, 0); // first cut chosen for each length

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            if (price[j] + dp[i - j] > dp[i]) {
                dp[i] = price[j] + dp[i - j];
                firstCut[i] = j;
            }
        }
    }

    cout << "\n  Maximum revenue for rod of length " << n << ": " << dp[n] << "\n";

    /* Print all optimal revenues */
    cout << "\n  Optimal revenue table:\n";
    cout << "  Length  : ";
    for (int i = 0; i <= n; i++) cout << setw(4) << i;
    cout << "\n  Revenue : ";
    for (int i = 0; i <= n; i++) cout << setw(4) << dp[i];
    cout << "\n";

    /* Trace optimal cuts */
    cout << "\n  Optimal cuts for length " << n << ": ";
    int rem = n;
    while (rem > 0) {
        cout << firstCut[rem];
        rem -= firstCut[rem];
        if (rem > 0) cout << " + ";
    }
    cout << "\n";

    pauseForUser();
}

// ============================================================
//  ABOUT / PROJECT INFO SCREEN
// ============================================================
void showAbout() {
    printHeader("ABOUT THIS PROJECT");
    cout << "\n"
         << "  ┌─────────────────────────────────────────────────────┐\n"
         << "  │         DYNAMIC PROGRAMMING TOOLKIT v1.0            │\n"
         << "  │         B.Tech CSE Academic Project                 │\n"
         << "  └─────────────────────────────────────────────────────┘\n\n"
         << "  WHAT IS DYNAMIC PROGRAMMING?\n\n"
         << "  Dynamic Programming (DP) is an algorithmic technique for\n"
         << "  solving optimisation problems by breaking them down into\n"
         << "  simpler overlapping sub-problems and storing their results.\n\n"
         << "  KEY PROPERTIES:\n"
         << "   1. Optimal Substructure  — optimal solution contains\n"
         << "      optimal solutions to sub-problems.\n"
         << "   2. Overlapping Sub-problems — same sub-problems recur\n"
         << "      multiple times; DP avoids recomputation.\n\n"
         << "  TWO APPROACHES:\n"
         << "   • Top-Down (Memoization)  — recursive + cache.\n"
         << "   • Bottom-Up (Tabulation)  — iterative table fill.\n\n"
         << "  PROBLEMS INCLUDED:\n"
         << "   1. Fibonacci Sequence\n"
         << "   2. 0/1 Knapsack\n"
         << "   3. Longest Common Subsequence\n"
         << "   4. Longest Increasing Subsequence\n"
         << "   5. Matrix Chain Multiplication\n"
         << "   6a. Coin Change (Min Coins)\n"
         << "   6b. Coin Change (Number of Ways)\n"
         << "   7. Edit Distance\n"
         << "   8. Rod Cutting\n\n"
         << "  COMPLEXITY SUMMARY:\n"
         << "  ┌──────────────────────────────┬──────────┬──────────┐\n"
         << "  │ Problem                      │ Time     │ Space    │\n"
         << "  ├──────────────────────────────┼──────────┼──────────┤\n"
         << "  │ Fibonacci (DP)               │ O(n)     │ O(n)     │\n"
         << "  │ 0/1 Knapsack                 │ O(nW)    │ O(nW)    │\n"
         << "  │ LCS                          │ O(mn)    │ O(mn)    │\n"
         << "  │ LIS                          │ O(n^2)   │ O(n)     │\n"
         << "  │ Matrix Chain Multiplication  │ O(n^3)   │ O(n^2)   │\n"
         << "  │ Coin Change                  │ O(S*n)   │ O(S)     │\n"
         << "  │ Edit Distance                │ O(mn)    │ O(mn)    │\n"
         << "  │ Rod Cutting                  │ O(n^2)   │ O(n)     │\n"
         << "  └──────────────────────────────┴──────────┴──────────┘\n\n";
    pauseForUser();
}

// ============================================================
//  MAIN MENU
// ============================================================
void showMenu() {
    cout << "\n";
    printLine('=');
    cout << "       DYNAMIC PROGRAMMING TOOLKIT\n";
    cout << "       B.Tech CSE Academic Project\n";
    printLine('=');
    cout << "\n"
         << "   1.  Fibonacci Sequence (Memo + Tabulation)\n"
         << "   2.  0/1 Knapsack Problem\n"
         << "   3.  Longest Common Subsequence (LCS)\n"
         << "   4.  Longest Increasing Subsequence (LIS)\n"
         << "   5.  Matrix Chain Multiplication\n"
         << "   6.  Coin Change — Minimum Coins\n"
         << "   7.  Coin Change — Number of Ways\n"
         << "   8.  Edit Distance (Levenshtein)\n"
         << "   9.  Rod Cutting Problem\n"
         << "   10. About / Project Info\n"
         << "   0.  Exit\n\n";
    printLine('-');
}

// ============================================================
//  ENTRY POINT
// ============================================================
int main() {
    int choice = -1;

    while (true) {
        showMenu();
        cout << "  Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  [!] Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:  runFibonacci();     break;
            case 2:  runKnapsack();      break;
            case 3:  runLCS();           break;
            case 4:  runLIS();           break;
            case 5:  runMCM();           break;
            case 6:  runCoinChangeMin(); break;
            case 7:  runCoinChangeWays();break;
            case 8:  runEditDistance();  break;
            case 9:  runRodCutting();    break;
            case 10: showAbout();        break;
            case 0:
                cout << "\n  Thank you for using the DP Toolkit. Goodbye!\n\n";
                return 0;
            default:
                cout << "  [!] Invalid choice. Please choose between 0 and 10.\n";
        }
    }

    return 0;
}
