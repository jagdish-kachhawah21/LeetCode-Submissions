# LeetCode 48 – Rotate Image (90° Clockwise)

## Quick revision: Matrix rotation tricks

- **90° clockwise** = Transpose + Reverse every row
- **180°** = Reverse every row + Reverse every column
- **270° clockwise (90° anticlockwise)** = Transpose + Reverse every column

> For 180°, reversing every row means reversing the elements within each row; reversing every column means reversing the order of elements within each column.

---

## Problem statement

Given an `N × N` square matrix, rotate it **90 degrees clockwise**.

The rotation must be done **in-place**, meaning we should modify the given matrix instead of creating another matrix.

## 1. Brute-force approach – use another matrix

Create a second `N × N` matrix and place each element at its rotated position.

### Index observation

An element at:

```cpp
matrix[i][j]
```

moves to:

```cpp
answer[j][n - 1 - i]
```

So the assignment is:

```cpp
answer[j][n - 1 - i] = matrix[i][j];
```

### Complexity

- **Time:** `O(N²)` – visit every matrix element once.
- **Auxiliary space:** `O(N²)` – create another matrix.

This approach works, but it does not satisfy the in-place requirement.

## 2. Optimal approach – in-place

The key observation is:

1. Transposing changes rows into columns and columns into rows.
2. After transposing, reverse every row.
3. The result is a 90° clockwise rotation.

### Step 1: Transpose the matrix

Transpose means swapping:

```cpp
matrix[i][j]
matrix[j][i]
```

The diagonal elements stay in their original positions. Therefore, only traverse the upper triangle, excluding the diagonal:

```cpp
for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
        swap(matrix[i][j], matrix[j][i]);
    }
}
```

For example:

Before transpose:

```text
1 2 3
4 5 6
7 8 9
```

After transpose:

```text
1 4 7
2 5 8
3 6 9
```

### Step 2: Reverse every row

Reverse the elements in each row:

```cpp
for (int i = 0; i < n; i++) {
    reverse(matrix[i].begin(), matrix[i].end());
}
```

After reversing every row:

```text
7 4 1
8 5 2
9 6 3
```

This is the matrix rotated 90° clockwise.

## 3. My implementation – manual swapping

The same operations can be implemented without using the `swap()` and `reverse()` functions.

```cpp
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = matrix.size();

        // Step 1: Transpose the matrix
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                if (i == j) {
                    continue;
                } else {
                    int temp = matrix[i][j];
                    matrix[i][j] = matrix[j][i];
                    matrix[j][i] = temp;
                }
            }
        }

        // Step 2: Reverse every row manually
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n / 2; j++) {
                int temp = matrix[i][j];
                matrix[i][j] = matrix[i][n - j - 1];
                matrix[i][n - j - 1] = temp;
            }
        }
    }
};
```

### Manual swapping vs. STL functions

**Manual transpose swap:**

```cpp
int temp = matrix[i][j];
matrix[i][j] = matrix[j][i];
matrix[j][i] = temp;
```

Equivalent to:

```cpp
swap(matrix[i][j], matrix[j][i]);
```

**Manual row reversal:**

```cpp
int temp = matrix[i][j];
matrix[i][j] = matrix[i][n - j - 1];
matrix[i][n - j - 1] = temp;
```

Equivalent to:

```cpp
reverse(matrix[i].begin(), matrix[i].end());
```

Both versions implement the **same algorithm**. The manual version helps understand how swapping and reversing work internally.

## 4. Complexity analysis

### Transpose

Only the upper triangle is traversed. Each pair is swapped once.

- **Time:** `O(N²)`

### Reverse every row

There are `N` rows, and each row takes approximately `N/2` swaps.

- **Time:** `O(N × N/2) = O(N²)`

### Overall

- **Time complexity:** `O(N²)`
- **Auxiliary space complexity:** `O(1)` – the matrix is modified in-place and only a temporary variable is used.

This is optimal in asymptotic time for an `N × N` matrix because all `N²` elements may need to be moved.

## 5. Important loop observations

- In transpose, start `j` from `i + 1` to skip the diagonal and avoid swapping a pair twice.
- In the manual reversal loop, `j < n / 2` is enough because each swap handles two elements.
- `matrix[i][n - j - 1]` accesses the element at the opposite end of the current row.
- `matrix[i]` represents the entire row; `matrix[i][j]` represents one element.

## Quick revision

| Rotation | Operations |
|---|---|
| 90° clockwise | Transpose + Reverse every row |
| 180° | Reverse every row + Reverse every column |
| 270° clockwise | Transpose + Reverse every column |

**Remember:** For LeetCode 48, the in-place approach is **Transpose → Reverse every row**.
