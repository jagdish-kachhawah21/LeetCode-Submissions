# Spiral Matrix Traversal

**Problem:** Given an `N x M` matrix, return its elements in spiral order.

## 1. Pattern / Observation

The matrix is traversed layer by layer, starting from the outer boundary and moving towards the centre.

The direction is always:

1. Left to Right
2. Top to Bottom
3. Right to Left
4. Bottom to Top

After one complete layer, shrink the boundaries and repeat.

## 2. Four Boundaries

We use four variables to track the part of the matrix that is not yet traversed:

| Variable | Meaning | Initial value |
|---|---|---|
| `top` | First remaining row | `0` |
| `bottom` | Last remaining row | `n - 1` |
| `left` | First remaining column | `0` |
| `right` | Last remaining column | `m - 1` |

Here:
- `n = mat.size()` gives the number of rows.
- `m = mat[0].size()` gives the number of columns.

## 3. Traversal Steps

### Step 1: Left to Right

- Keep the `top` row fixed.
- Move the column index from `left` to `right`.
- Add `mat[top][i]` to the answer.
- After finishing the row, increment `top` because that row is done.

### Step 2: Top to Bottom

- Keep the `right` column fixed.
- Move the row index from `top` to `bottom`.
- Add `mat[i][right]` to the answer.
- After finishing the column, decrement `right`.

### Step 3: Right to Left

- First check `top <= bottom` to make sure an unvisited row still exists.
- Keep the `bottom` row fixed.
- Move the column index from `right` to `left`.
- Add `mat[bottom][i]` to the answer.
- After finishing the row, decrement `bottom`.

### Step 4: Bottom to Top

- First check `left <= right` to make sure an unvisited column still exists.
- Keep the `left` column fixed.
- Move the row index from `bottom` to `top`.
- Add `mat[i][left]` to the answer.
- After finishing the column, increment `left`.

Repeat these four steps while:

`top <= bottom && left <= right`

This condition means that at least one unvisited row and one unvisited column remain.

## 4. C++ Code

```cpp
vector<int> spiralMatrix(vector<vector<int>>& mat) {
    int n = mat.size();
    int m = mat[0].size();

    int left = 0, right = m - 1;
    int top = 0, bottom = n - 1;

    vector<int> ans;

    while (top <= bottom && left <= right) {

        // 1. Left to Right
        for (int i = left; i <= right; i++) {
            ans.push_back(mat[top][i]);
        }
        top++;

        // 2. Top to Bottom
        for (int i = top; i <= bottom; i++) {
            ans.push_back(mat[i][right]);
        }
        right--;

        // 3. Right to Left
        if (top <= bottom) {
            for (int i = right; i >= left; i--) {
                ans.push_back(mat[bottom][i]);
            }
            bottom--;
        }

        // 4. Bottom to Top
        if (left <= right) {
            for (int i = bottom; i >= top; i--) {
                ans.push_back(mat[i][left]);
            }
            left++;
        }
    }

    return ans;
}
```

> This is the function shown in the tutorial screenshot. It assumes the input matrix is non-empty, as in the usual problem constraints.

## 5. Why Are the Two `if` Conditions Needed?

The boundary values change after each traversal. In a matrix with only one remaining row or one remaining column, blindly performing all four directions can add the same elements more than once.

- `if (top <= bottom)` prevents the Right-to-Left traversal when no remaining row exists.
- `if (left <= right)` prevents the Bottom-to-Top traversal when no remaining column exists.

These checks handle the edge cases as the spiral reaches the centre.

## 6. Dry Run

Consider:

```text
1   2   3   4
5   6   7   8
9  10  11  12
13 14  15  16
```

Traversal order:

```text
1 -> 2 -> 3 -> 4
                 |
5 <- 6 <- 7 <- 8
|
9 -> 10 -> 11 -> 12
                 |
13 <- 14 <- 15 <- 16
```

The actual spiral sequence is:

```text
1, 2, 3, 4, 8, 12, 16, 15, 14, 13,
9, 5, 6, 7, 11, 10
```

After the outer layer is completed, the boundaries move inward and the remaining inner matrix is traversed in the same order.

## 7. Complexity Analysis

Let `N` be the number of rows and `M` be the number of columns.

- **Time Complexity: `O(N * M)`**  
  Every matrix element is visited and added to the answer once.

- **Space Complexity: `O(N * M)` for the answer vector.**  
  The traversal itself uses only four boundary variables, so the auxiliary space excluding the returned answer is `O(1)`.

## 8. Quick Revision

- Spiral direction: **Right -> Down -> Left -> Up**.
- Track the unvisited area using `top`, `bottom`, `left`, and `right`.
- After each direction, move the corresponding boundary inward.
- Main loop condition: `top <= bottom && left <= right`.
- Before traversing Right-to-Left, check `top <= bottom`.
- Before traversing Bottom-to-Top, check `left <= right`.
- Time: `O(N * M)`.
- Auxiliary space excluding output: `O(1)`.

## 9. Common Mistakes to Avoid

1. Forgetting to update a boundary after completing a direction.
2. Using `i <= right` or `i <= bottom` incorrectly when moving in reverse; reverse loops should use `i >= left` or `i >= top`.
3. Forgetting the two `if` checks, which can cause duplicate traversal in a single row or column.
4. Confusing rows and columns: `mat.size()` is rows, while `mat[0].size()` is columns.
