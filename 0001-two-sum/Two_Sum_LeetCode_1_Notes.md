# LeetCode 1 – Two Sum

## Problem
Given an array `nums` and an integer `target`, return the indices of the two numbers such that their sum equals `target`.

Each input has exactly one solution, and we cannot use the same element twice.

---

## 1. Brute Force Solution

**Approach:**
- Use two nested loops.
- The outer loop selects the first element.
- The inner loop selects the second element, starting from `i + 1`.
- Check whether their sum equals the target.
- If a pair is found, return both indices.

```cpp
for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
        if (nums[i] + nums[j] == target && i != j) {
            ans.push_back(i);
            ans.push_back(j);
            return ans;
        }
    }
}
```

**Complexity:**
- Time: O(N²) – Two nested loops.
- Space: O(1) – No additional data structure (excluding output).

---

## 2. Better Solution – Hashing Using `map`

**Approach:**

The main idea is:

`x + y = target`

If we already know `x`, we can calculate the number we need:

`y = target - x`

Instead of checking every pair, store previously visited elements and their indices in a map.

**Algorithm:**
1. Create a map to store elements and their indices.
2. Traverse the array.
3. For each element:
   - Store the current element in `a`.
   - Calculate `moreNeeded = target - a`.
   - Search for `moreNeeded` in the map using `find()`.
4. If the required number exists, return the current index and the stored index.
5. Otherwise, insert the current element and its index into the map.

```cpp
map<int, int> mpp;

for (int i = 0; i < n; i++) {
    int a = nums[i];
    int moreNeeded = target - a;

    if (mpp.find(moreNeeded) != mpp.end()) {
        ans.push_back(i);
        ans.push_back(mpp[moreNeeded]);
        return ans;
    }

    mpp[a] = i;
}
```

**Understanding `map<int, int>`:**
- `map` is an ordered map.
- Key = Array element.
- Value = Index of that element.
- Keys are stored in sorted order.

**Understanding `find()`:**
- `mpp.find(key)` searches for a key.
- If the key exists, it returns an iterator pointing to that element.
- If the key doesn't exist, it returns `mpp.end()`.
- Therefore, `mpp.find(key) != mpp.end()` means the key exists.

**Complexity:**
- Time: O(N log N) – Each lookup and insertion takes O(log N).
- Space: O(N) – Map stores elements and their indices.

---

## 3. Optimized Hashing Solution – `unordered_map`

The logic is exactly the same as the previous approach. The only change is using `unordered_map` instead of `map`.

```cpp
unordered_map<int, int> mpp;

for (int i = 0; i < n; i++) {
    int a = nums[i];
    int moreNeeded = target - a;

    if (mpp.find(moreNeeded) != mpp.end()) {
        ans.push_back(i);
        ans.push_back(mpp[moreNeeded]);
        return ans;
    }

    mpp[a] = i;
}
```

**Understanding `unordered_map`:**
- `unordered_map` is an unordered map.
- It uses a hash table.
- It does not store keys in sorted order.
- Lookup and insertion take O(1) on average.

**Complexity:**
- Average Time: O(N).
- Worst-case Time: O(N²), due to hash collisions.
- Space: O(N).

**Important: `map` vs `unordered_map`**

| Operation | `map` | `unordered_map` |
|---|---|---|
| Ordering | Sorted keys | No sorted order |
| Implementation | Balanced BST | Hash Table |
| `find()` average | O(log N) | O(1) |
| `find()` worst | O(log N) | O(N) |
| Overall Two Sum average | O(N log N) | O(N) |
| Overall Two Sum worst | O(N log N) | O(N²) |

---

## 4. Slightly Better / Two-Pointer Approach (Greedy)

**Main idea:**

Use two pointers:
- `left` starts at index 0.
- `right` starts at the last index.
- Sort the array first.
- Compare the sum of the two pointed elements with the target.

**Algorithm:**
1. Sort the array.
2. Initialize `left = 0` and `right = n - 1`.
3. While `left < right`:
   - If sum is smaller than target, increment `left`.
   - If sum is greater than target, decrement `right`.
   - If sum equals target, the pair is found.
4. If the pointers cross, no pair exists.

```cpp
sort(nums.begin(), nums.end());

int i = 0, j = n - 1;

while (i < j) {
    int sum = nums[i] + nums[j];

    if (sum < target) {
        i++;
    }
    else if (sum > target) {
        j--;
    }
    else {
        // Pair found
        return {i, j};
    }
}
```

**Complexity:**
- Sorting: O(N log N).
- Two-pointer traversal: O(N).
- Overall Time: O(N log N).
- Auxiliary Space: Depends on the sorting implementation; `std::sort` typically uses O(log N) stack space.

**Important limitation:**

This approach is useful when we only need to determine whether a pair exists or return the pair of values.

For the original Two Sum problem, we need the original indices. Sorting `nums` changes their positions, so we must preserve the original indices (for example, by storing `{value, originalIndex}` pairs) if we want to use this approach to return indices.

---

## Final Comparison

| Approach | Time Complexity | Space Complexity |
|---|---|---|
| Brute Force | O(N²) | O(1) |
| Better – `map` | O(N log N) | O(N) |
| Optimized – `unordered_map` | O(N) average | O(N) |
| Two Pointers + Sorting | O(N log N) | Depends on sorting / stored indices |

## Key Takeaways

1. Brute force checks every possible pair.
2. Hashing avoids repeatedly searching the entire array.
3. `map` provides O(log N) lookup and insertion.
4. `unordered_map` provides O(1) average lookup and insertion.
5. Two pointers work efficiently on sorted arrays.
6. Sorting can change original indices, so preserve indices when the problem asks for them.
7. In the hashing approach, check for the complement before inserting the current element. This prevents using the same element twice.
