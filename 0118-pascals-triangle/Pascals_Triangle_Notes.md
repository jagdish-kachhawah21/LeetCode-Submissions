# Pascal's Triangle — Striver A2Z DSA Notes

## 1. What is Pascal's Triangle?

Pascal's Triangle is a triangular arrangement of numbers with these rules:

- Every row starts and ends with `1`.
- Every inner element is the sum of the two elements directly above it.
- The 1-based row number `n` contains exactly `n` elements.

Example (`n = 5`):

```text
          1
        1   1
      1   2   1
    1   3   3   1
  1   4   6   4   1
```

There are **three common problem types** based on Pascal's Triangle:

1. Find the element at a given row and column.
2. Return the complete `n`th row.
3. Generate the first `n` rows (the entire triangle).

---

## 2. Type 1 — Find an element at a given row and column

### Key observation: Combination formula

Using **1-based row and column numbers**, the element at row `R`, column `C` is:

\[
\binom{R-1}{C-1}
=
\frac{(R-1)!}{(C-1)!(R-C)!}
\]

For example, row `5`, column `3`:

\[
\binom{4}{2} = \frac{4!}{2!\,2!} = 6
\]

### Efficient way to calculate nCr

Instead of calculating three factorials, cancel the common terms.

For example:

\[
\binom{7}{3}
= \frac{7!}{3!\,4!}
= \frac{7 \times 6 \times 5}{3 \times 2 \times 1}
= 35
\]

General pattern:

- Multiply the numerator by `n`, `n-1`, `n-2`, ...
- Divide by `1`, `2`, `3`, ...
- Repeat `r` times.

```cpp
long long nCr(int n, int r) {
    long long result = 1;

    for (int i = 0; i < r; i++) {
        result = result * (n - i);
        result = result / (i + 1);
    }

    return result;
}
```

To find the element at row `R`, column `C`:

```cpp
long long element = nCr(R - 1, C - 1);
```

**Complexity of `nCr`:**
- Time: `O(r)`
- Auxiliary space: `O(1)`

> Use `long long` for intermediate calculations to reduce the risk of integer overflow. The final result must still fit the required return type.

---

## 3. Type 2 — Return the complete nth row

Suppose `n = 6`. The required row is:

```text
1 5 10 10 5 1
```

### Approach 1: Repeatedly calculate nCr (Brute Force)

For a 1-based row `n`, calculate each column using:

\[
\binom{n-1}{c-1}
\]

where `c` goes from `1` to `n`.

```cpp
vector<int> getRow(int n) {
    vector<int> row;

    for (int c = 1; c <= n; c++) {
        row.push_back(nCr(n - 1, c - 1));
    }

    return row;
}
```

Each `nCr` call takes up to `O(n)` time, and we call it `n` times.

- Time: `O(n^2)`
- Auxiliary space: `O(1)` excluding the output row.

### Approach 2: Generate the row using the previous element (Optimal)

**Key observation:** We do not need to calculate every element from scratch.

For row `n = 6`:

```text
Column (0-based):  0   1   2   3   4   5
Element:           1   5  10  10   5   1
```

Start with `ans = 1`. Generate each next element using:

\[
ans = ans \times \frac{n-i}{i}
\]

Here:
- `n` is the 1-based row number.
- `i` is the 1-based divisor/step, starting from `1`.
- The loop runs from `i = 1` to `n - 1`.

```cpp
vector<int> getRow(int n) {
    vector<int> row;
    long long ans = 1;

    row.push_back(1);

    for (int i = 1; i < n; i++) {
        ans = ans * (n - i);
        ans = ans / i;

        row.push_back((int)ans);
    }

    return row;
}
```

For `n = 6`:

| Step (`i`) | Calculation | New element |
|---:|---|---:|
| Start | `ans = 1` | 1 |
| 1 | `1 * 5 / 1` | 5 |
| 2 | `5 * 4 / 2` | 10 |
| 3 | `10 * 3 / 3` | 10 |
| 4 | `10 * 2 / 4` | 5 |
| 5 | `5 * 1 / 5` | 1 |

Result: `[1, 5, 10, 10, 5, 1]`

**Complexity:**
- Time: `O(n)` — one loop to generate `n` elements.
- Auxiliary space: `O(1)` excluding the output row.

---

## 4. Type 3 — Generate the first n rows (entire triangle)

For `n = 5`, return a 2D vector:

```text
[
  [1],
  [1, 1],
  [1, 2, 1],
  [1, 3, 3, 1],
  [1, 4, 6, 4, 1]
]
```

### Approach 1: Calculate every element using nCr (Brute Force)

- Run an outer loop for rows `1` to `n`.
- For each row, run an inner loop for columns `1` to the current row number.
- Calculate each element using `nCr(row - 1, col - 1)`.
- Store the generated row in the 2D answer vector.

This repeatedly calculates combinations, so it is slower.

- Time: `O(n^3)` using the `O(r)` nCr function.
- Output space: `O(n^2)`.

### Approach 2: Reuse the optimized row-generation function

We already have a function that generates one complete row in `O(row)` time.

So:
1. Run a loop from row `1` to `n`.
2. Generate the current row using `getRow(row)`.
3. Add that row to the 2D answer vector.
4. Return the answer.

```cpp
vector<vector<int>> generate(int n) {
    vector<vector<int>> triangle;

    for (int row = 1; row <= n; row++) {
        triangle.push_back(getRow(row));
    }

    return triangle;
}
```

**Complexity:**
- Time: `O(n^2)` — generating rows of sizes `1, 2, ..., n` takes `1 + 2 + ... + n` operations.
- Output space: `O(n^2)` — all triangle elements must be stored.
- Auxiliary space: `O(1)` excluding the returned triangle and the temporary row/output storage.

---

## 5. Important indexing distinction

This is especially important when solving LeetCode 119 — **Pascal's Triangle II**.

The video uses **1-based row numbering**:
- First row is row `1`.
- Sixth row is row `6`.
- The sixth row has six elements.

LeetCode 119 uses a **0-based `rowIndex`**:
- First row has `rowIndex = 0`.
- Sixth row has `rowIndex = 5`.
- The requested row contains `rowIndex + 1` elements.

If you generate all rows from the beginning, the requested row is:

```cpp
return triangle[rowIndex];
```

Not:

```cpp
return triangle[rowIndex - 1]; // Wrong for 0-based indexing
```

For `rowIndex = 0`, `rowIndex - 1` becomes `-1`, which is an invalid vector index and can cause a runtime error.

---

## 6. Quick revision

| Problem type | Main idea | Time complexity |
|---|---|---:|
| 1. Find one element | `nCr(R - 1, C - 1)` | `O(C)` with the taught nCr loop |
| 2. Generate one row — brute force | Calculate each element with nCr | `O(n^2)` |
| 2. Generate one row — optimal | Generate next value from previous value | `O(n)` |
| 3. Generate full triangle — brute force | nCr for every position | `O(n^3)` |
| 3. Generate full triangle — optimal | Reuse the row-generation function | `O(n^2)` |

### Key takeaways

- Every row starts and ends with `1`.
- Each inner element is the sum of the two elements above it.
- The element at 1-based row `R`, column `C` is `nCr(R - 1, C - 1)`.
- An `n`th row contains `n` elements.
- Use the previous element to generate the next element efficiently.
- Reuse the row-generation function to build the entire triangle.
- Be careful about **1-based row numbers vs. 0-based vector indices**.
