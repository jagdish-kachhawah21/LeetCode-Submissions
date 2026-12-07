class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {

        int n = nums.size();
        vector<int> ans;
        // ======BETTER SOLUTION =======
        // HASHING ---> apprach x + y=target so if we know x for ex: x=2 and
        // target =5 so we need to find y=3 and its index brute force solution
        map<int, int> mpp;
        for (int i = 0; i < n; i++) {
            int a = nums[i];
            int more = target - a;
            if (mpp.find(more) != mpp.end()) {
                ans.push_back(i);
                ans.push_back(mpp[more]);
                break;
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