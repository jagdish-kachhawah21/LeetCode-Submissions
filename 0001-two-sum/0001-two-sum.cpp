class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {

        int n = nums.size();
        vector<int> ans;
        // =====SLIGHTLY BETTER SOLUTION ===== Interviewwer might ask don't use
        // MAP 2 pointer approach -- greedy approach USED FOR JUST FINDING YES
        // OR NO sort the array left =0 and right = end pointer TC O(N) +
        // O(NlogN) -->for sorting // SC O(1) as we have solved the array
        // interviewer might say SC is O(N)
        // sort(nums.begin(), nums.end());
        // int i = 0, j = n - 1; // i-->left j-->right
        // while (i < j) {
        //     if (nums[i] + nums[j] < target) {
        //         i++;
        //     } else if (nums[i] + nums[j] > target) {
        //         j++;
        //     } else if (nums[i] + nums[j] == target) {
        //         return FOUND;
        //     } else {
        //         return NOT FOUND;
        //     }
        // }
        // ======BETTER SOLUTION ======= TC O(NlogN)
        // HASHING ---> apprach x + y=target so if we know x for ex: x=2 and
        // target =5 so we need to find y=3 and its index brute force solution
        // find() in an unordered_map takes O(N) in the worst case, not O(N²).
        // For your Two Sum notes, remember:
        // - map → O(log N) lookup.
        // - unordered_map → O(1) average lookup, O(N) worst-case lookup.
        // map<int, int> → Ordered Map.
        // unordered_map<int, int> → Unordered Map.
        unordered_map<int, int>
            mpp; // use afterward unordered as it is overall best O(1) instead of just map i.e ordered
        for (int i = 0; i < n; i++) {
            int a = nums[i];
            int moreNeeded = target - a;
            if (mpp.find(moreNeeded) != mpp.end()) {
                ans.push_back(i);
                ans.push_back(mpp[moreNeeded]);
                return ans;
            }
            mpp[a] = i; // key(element) = value(index(i))
        }

        // ====== BRUTE FORCE SOLUTION =======
        // for (int i = 0; i < n; i++) {
        //     for (int j = i+1; j < n; j++) {
        //         if (nums[i] + nums[j] == target && i!=j) {
        //             ans.push_back(i);
        //             ans.push_back(j);
        //             return ans;
        //         }
        //     }
        // }
        return ans;
    }
};