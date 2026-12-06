# Set Matrix Zeroes (LeetCode 73)

## Problem Information

- **LeetCode Problem:** 73. Set Matrix Zeroes
- **Problem Statement:** Given an $n \times m$ matrix (where $n$ and $m$ can be equal or different), if an element is `0`, set its entire row and entire column to `0`.
- **Important Conditions & Catch:**
  - You must modify the matrix **in-place** (in a `void` function, you modify the input matrix directly without returning a new one).
  - **Crucial Rule:** Only act on the `0`s that were **originally present** in the initial matrix. If you turn a `1` into a `0` during your traversal, do **not** treat that newly created `0` as a trigger to zero out its own row and column.
  - *Additional Clarification:* While the lecture explains the logic using a binary matrix (`0`s and `1`s) for simplicity, LeetCode 73 allows any 32-bit integer values (including negative numbers). Keep this in mind for the Brute Force marker.

---

## Approach 1: Brute Force

### Intuition
The most direct thought is: whenever we find a `0`, immediately go across its entire row and entire column and convert every element to `0`.

**Why immediate `0` replacement fails:**
If you immediately overwrite `1`s with `0`s while iterating, later iterations will mistake those newly created `0`s for original `0`s and falsely wipe out additional rows and columns.

**How to fix it:**
Instead of turning non-zero elements directly into `0`, mark them with a placeholder value like `-1`. Only original `0`s stay as `0`. Once the entire matrix has been scanned and marked, do one final pass to convert all `-1`s into `0`s.

### Step-by-Step Algorithm
1. Traverse the matrix using two nested loops (`i` from `0` to `n - 1`, `j` from `0` to `m - 1`).
2. Whenever `matrix[i][j] == 0`:
   - Call `markRow(i)`: loop through all columns `j` in row `i`; if `matrix[i][j] != 0`, set `matrix[i][j] = -1`.
   - Call `markCol(j)`: loop through all rows `i` in column `j`; if `matrix[i][j] != 0`, set `matrix[i][j] = -1`.
3. Do a second full traversal of the matrix. Whenever `matrix[i][j] == -1`, set `matrix[i][j] = 0`.

### C++ Implementation

```cpp
void markRow(vector<vector<int>> &matrix, int n, int m, int i) {
    // Set all non-zero elements in row i as -1
    for (int j = 0; j < m; j++) {
        if (matrix[i][j] != 0) {
            matrix[i][j] = -1;
        }
    }
}

void markCol(vector<vector<int>> &matrix, int n, int m, int j) {
    // Set all non-zero elements in column j as -1
    for (int i = 0; i < n; i++) {
        if (matrix[i][j] != 0) {
            matrix[i][j] = -1;
        }
    }
}

void setZeroes(vector<vector<int>>& matrix) {
    int n = matrix.size();
    int m = matrix[0].size();

    // Step 1: Traverse and mark rows & columns with -1
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (matrix[i][j] == 0) {
                markRow(matrix, n, m, i);
                markCol(matrix, n, m, j);
            }
        }
    }

    // Step 2: Convert all -1s to 0
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (matrix[i][j] == -1) {
                matrix[i][j] = 0;
            }
        }
    }
}
```

### Dry Run

**Input Matrix ($3 \times 3$):**
```text
[ [1, 1, 1],
  [1, 0, 1],
  [1, 1, 1] ]
```

| Pass | `(i, j)` | Current Value | Action | Matrix State |
| :--- | :--- | :--- | :--- | :--- |
| **Pass 1** | `(0,0)` to `(1,0)` | `1` | Ignore | Unchanged |
| **Pass 1** | `(1,1)` | `0` | Mark row `1` and col `1` non-zeros as `-1` | `[[1,-1,1], [-1,0,-1], [1,-1,1]]` |
| **Pass 1** | `(1,2)` to `(2,2)` | `-1` or `1` | Ignore (`!= 0`) | Unchanged |
| **Pass 2** | `(0,1), (1,0), (1,2), (2,1)` | `-1` | Convert `-1` to `0` | `[[1,0,1], [0,0,0], [1,0,1]]` |

### Complexity Analysis
- **Time Complexity:** $O((N \times M) \times (N + M)) + O(N \times M)$
  - Outer nested loops run $N \times M$ times. In the worst case, for every cell, `markRow` takes $O(M)$ and `markCol` takes $O(N)$.
  - The second pass to replace `-1` with `0` takes $O(N \times M)$.
  - Overall, this approaches cubic time complexity $O(N^3)$ when $N \approx M$.
- **Auxiliary Space Complexity:** $O(1)$
  - No extra data structures are used; modifications happen directly inside the matrix.

### Limitations
- Time complexity is roughly $O(N^3)$, which is too slow for interviews.
- **Data Assumption Flaw:** Using `-1` as a marker fails if the input matrix legitimately contains `-1` as a valid element (which LeetCode test cases do).

---

## Approach 2: Better Solution (Using Extra Hash Arrays)

### What Was Inefficient & Key Observation
- In the Brute Force approach, we repeatedly traversed entire rows and columns every time we saw a `0`.
- **Observation:** A cell `matrix[i][j]` will become `0` in the final matrix if **either** row `i` contains at least one original `0` **or** column `j` contains at least one original `0`.
- Instead of modifying the matrix immediately, we can maintain two separate tracking arrays (`row` of size $N$ and `col` of size $M$) initialized to `0`. Whenever we see `matrix[i][j] == 0`, we simply mark `row[i] = 1` and `col[j] = 1`.

### Step-by-Step Algorithm
1. Create two arrays: `row[n] = {0}` and `col[m] = {0}`.
2. **First Traversal:** Iterate through every cell `(i, j)`:
   - If `matrix[i][j] == 0`, set `row[i] = 1` and `col[j] = 1`.
3. **Second Traversal:** Iterate through every cell `(i, j)` again:
   - If `row[i] == 1 || col[j] == 1`, set `matrix[i][j] = 0`.

### C++ Implementation

```cpp
void setZeroes(vector<vector<int>>& matrix) {
    int n = matrix.size();
    int m = matrix[0].size();

    vector<int> row(n, 0); // Tracks which rows need to be zeroed
    vector<int> col(m, 0); // Tracks which columns need to be zeroed

    // Step 1: Mark the row and col arrays
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (matrix[i][j] == 0) {
                row[i] = 1;
                col[j] = 1;
            }
        }
    }

    // Step 2: Update the matrix based on marked rows and columns
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (row[i] == 1 || col[j] == 1) {
                matrix[i][j] = 0;
            }
        }
    }
}
```

### Dry Run

**Input Matrix ($3 \times 4$):**
```text
[ [1, 1, 1, 1],
  [1, 0, 1, 1],
  [1, 1, 0, 1] ]
```

**Pass 1 (Marking `row` and `col`):**

| `(i, j)` | Value | Action | `row` (`size 3`) | `col` (`size 4`) |
| :--- | :--- | :--- | :--- | :--- |
| Initial | - | Initialize with `0` | `[0, 0, 0]` | `[0, 0, 0, 0]` |
| `(1, 1)` | `0` | Mark `row[1] = 1`, `col[1] = 1` | `[0, 1, 0]` | `[0, 1, 0, 0]` |
| `(2, 2)` | `0` | Mark `row[2] = 1`, `col[2] = 1` | `[0, 1, 1]` | `[0, 1, 1, 0]` |

**Pass 2 (Rebuilding Matrix):**
- Row `0` (`row[0] == 0`): Only cells where `col[j] == 1` (`j = 1, 2`) become `0` $\rightarrow$ `[1, 0, 0, 1]`.
- Row `1` (`row[1] == 1`): Entire row becomes `0` $\rightarrow$ `[0, 0, 0, 0]`.
- Row `2` (`row[2] == 1`): Entire row becomes `0` $\rightarrow$ `[0, 0, 0, 0]`.

### Complexity Analysis
- **Time Complexity:** $O(2 \times N \times M) \approx O(N \times M)$
  - Two separate full traversals of the $N \times M$ matrix.
- **Auxiliary Space Complexity:** $O(N) + O(M)$
  - Extra space used for the `row` array of size $N$ and `col` array of size $M$.

### Why It Is Better
- Drops time complexity from $O(N^3)$ down to $O(N \times M)$, which is the theoretical lower bound for time since every element in the matrix must be visited at least once.
- Works for any integer values (positive, negative, or zero) without needing a dummy marker like `-1`.

---

## Approach 3: Optimal Solution (In-Place Tracking)

### Core Intuition
Since time complexity cannot be improved beyond $O(N \times M)$, the interviewer will ask you to optimize the **Auxiliary Space Complexity** from $O(N + M)$ down to $O(1)$.

To achieve $O(1)$ space, we store the tracking arrays **inside the matrix itself**:
- Use the **0th column** (`matrix[...][0]`) to act as our `row` tracker.
- Use the **0th row** (`matrix[0][...]`) to act as our `col` tracker.

### Important Observations & Edge Cases
1. **The Overlap Problem at `(0, 0)`:**
   - Both the 0th row and 0th column share cell `matrix[0][0]`. If we use `matrix[0][0]` for both, a zero in column `0` would overwrite the marker for row `0` (and vice versa), causing wrong results.
   - **Solution:** Let `matrix[0][0]` represent the marker for **row `0`**, and use a single extra variable `col0 = 1` to represent the marker for **column `0`**. Thus, the 0th row tracker spans `matrix[0][1 ... m-1]` plus `col0`.
2. **Order of Updating Cells (Crucial!):**
   - **Do NOT modify the 0th row and 0th column first!** Because they hold our tracking flags, changing them early would corrupt the flags needed for the remaining inner cells.
   - **Step A:** First update the inner submatrix (`i` from `1` to `n-1`, `j` from `1` to `m-1`).
   - **Step B:** Next, update the **0th row** (`matrix[0][1 ... m-1]`) if `matrix[0][0] == 0`. Why 0th row before 0th column? Because the 0th row depends on `matrix[0][0]`, whereas the 0th column depends on the separate variable `col0`. Updating the 0th column first could overwrite `matrix[0][0]`, which would falsely zero out the 0th row!
   - **Step C:** Finally, update the **0th column** (`matrix[0 ... n-1][0]`) if `col0 == 0`.

### Step-by-Step Algorithm
1. Initialize `int col0 = 1`.
2. **Step 1 (Mark trackers):** Traverse the entire matrix (`i` from `0` to `n-1`, `j` from `0` to `m-1`):
   - If `matrix[i][j] == 0`:
     - Mark the row tracker: `matrix[i][0] = 0`.
     - Mark the column tracker: if `j != 0`, set `matrix[0][j] = 0`; else (`j == 0`), set `col0 = 0`.
3. **Step 2 (Update inner matrix):** Traverse from `i = 1` to `n-1` and `j = 1` to `m-1`:
   - If `matrix[i][j] != 0`:
     - If `matrix[i][0] == 0 || matrix[0][j] == 0`, set `matrix[i][j] = 0`.
4. **Step 3 (Update 0th row):** If `matrix[0][0] == 0`, loop `j` from `0` to `m-1` and set `matrix[0][j] = 0`.
5. **Step 4 (Update 0th column):** If `col0 == 0`, loop `i` from `0` to `n-1` and set `matrix[i][0] = 0`.

### C++ Implementation

```cpp
void setZeroes(vector<vector<int>>& matrix) {
    int n = matrix.size();
    int m = matrix[0].size();

    // int row[n] = {0}; -> matrix[..][0]
    // int col[m] = {0}; -> matrix[0][..]

    int col0 = 1;

    // Step 1: Traverse the matrix and mark 1st row & col accordingly
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (matrix[i][j] == 0) {
                // Mark i-th row
                matrix[i][0] = 0;

                // Mark j-th column
                if (j != 0)
                    matrix[0][j] = 0;
                else
                    col0 = 0;
            }
        }
    }

    // Step 2: Mark with 0 from (1,1) to (n-1, m-1)
    for (int i = 1; i < n; i++) {
        for (int j = 1; j < m; j++) {
            if (matrix[i][j] != 0) {
                // Check for col & row markers
                if (matrix[i][0] == 0 || matrix[0][j] == 0) {
                    matrix[i][j] = 0;
                }
            }
        }
    }

    // Step 3: Finally mark the 1st row & then 1st col
    if (matrix[0][0] == 0) {
        for (int j = 0; j < m; j++) {
            matrix[0][j] = 0;
        }
    }
    if (col0 == 0) {
        for (int i = 0; i < n; i++) {
            matrix[i][0] = 0;
        }
    }
}
```

### Detailed Dry Run

**Input Matrix ($4 \times 4$):**
```text
[ [1, 1, 1, 1],
  [1, 0, 1, 1],
  [1, 1, 0, 1],
  [0, 1, 1, 1] ]
```

**Step 1: Marking Trackers (`col0` starts at `1`)**

| `(i, j)` | Value | Action | `col0` | Matrix State |
| :--- | :--- | :--- | :--- | :--- |
| `(1, 1)` | `0` | `j != 0` $\rightarrow$ `matrix[1][0] = 0`, `matrix[0][1] = 0` | `1` | `[[1,0,1,1], [0,0,1,1], [1,1,0,1], [0,1,1,1]]` |
| `(2, 2)` | `0` | `j != 0` $\rightarrow$ `matrix[2][0] = 0`, `matrix[0][2] = 0` | `1` | `[[1,0,0,1], [0,0,1,1], [0,1,0,1], [0,1,1,1]]` |
| `(3, 0)` | `0` | `j == 0` $\rightarrow$ `matrix[3][0] = 0`, `col0 = 0` | `0` | `[[1,0,0,1], [0,0,1,1], [0,1,0,1], [0,1,1,1]]` |

**Step 2: Updating Inner Matrix (`i = 1..3`, `j = 1..3`)**
- Row `1` (`matrix[1][0] == 0`): `(1,2)` and `(1,3)` become `0`.
- Row `2` (`matrix[2][0] == 0`): `(2,1)` and `(2,3)` become `0`.
- Row `3` (`matrix[3][0] == 0`): `(3,1)`, `(3,2)`, and `(3,3)` become `0`.
- Matrix after Step 2:
```text
[ [1, 0, 0, 1],
  [0, 0, 0, 0],
  [0, 0, 0, 0],
  [0, 0, 0, 0] ]
```

**Step 3 & 4: Updating 0th Row and 0th Column**
1. Check `matrix[0][0] == 0`: It is `1` (`!= 0`), so row `0` stays `[1, 0, 0, 1]`. (Notice how `matrix[0][0]` stayed `1`!)
2. Check `col0 == 0`: It is `0`, so set `matrix[0][0]`, `matrix[1][0]`, `matrix[2][0]`, `matrix[3][0]` to `0`.

**Final Output Matrix:**
```text
[ [0, 0, 0, 1],
  [0, 0, 0, 0],
  [0, 0, 0, 0],
  [0, 0, 0, 0] ]
```

### Complexity Analysis
- **Time Complexity:** $O(2 \times N \times M) \approx O(N \times M)$
  - Step 1 traverses $N \times M$ elements.
  - Steps 2, 3, and 4 collectively visit the remaining elements once, adding up to another $N \times M$ operations.
- **Auxiliary Space Complexity:** $O(1)$
  - Only a single integer variable `col0` is allocated outside the input matrix.

### Why It Is Optimal
- Achieves the minimum possible time complexity $O(N \times M)$ while strictly using $O(1)$ auxiliary space by repurposing the input matrix's first row and column as hash arrays.

---

## Important Observations, Mistakes & Interview Takeaways

- **Comparison of Approaches:**

| Approach | Time Complexity | Auxiliary Space | Interview Viability |
| :--- | :--- | :--- | :--- |
| **Brute Force** | $O((N \times M)(N + M)) \approx O(N^3)$ | $O(1)$ | Explain briefly; fails if `-1` exists in input |
| **Better** | $O(N \times M)$ | $O(N + M)$ | Good stepping stone; interviewer will ask to optimize space |
| **Optimal** | $O(N \times M)$ | $O(1)$ | **Expected final solution** |

- **Common Mistake 1 (Overwriting `matrix[0][0]` in Step 1):** Forgetting the `if (j != 0)` check when marking columns. If `j == 0`, you must update `col0 = 0` instead of `matrix[0][0] = 0`, otherwise you falsely trigger zeroing of the entire 0th row.
- **Common Mistake 2 (Wrong Update Order in Step 3):** Updating the 0th column (`col0 == 0`) **before** checking `matrix[0][0] == 0` for the 0th row. If `col0 == 0`, setting `matrix[0][0] = 0` early will cause the 0th row check to falsely pass and zero out the entire first row. Always process the **0th row first, then the 0th column**.
- **Common Mistake 3 (Loop Boundaries in Step 2):** Starting the inner update loops from `0` instead of `1`. Always run `i` from `1` to `n-1` and `j` from `1` to `m-1` so you do not overwrite the marker headers prematurely.
- **C++ Matrix Dimensions:** Always extract dimensions safely using:
  ```cpp
  int n = matrix.size();       // Number of rows
  int m = matrix[0].size();    // Number of columns
  ```