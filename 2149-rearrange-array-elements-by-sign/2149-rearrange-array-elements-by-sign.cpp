class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums) {

        // // =====My Brute Force solutiom==== TC->O(N+N/2) SC->O(N)
        // int n = nums.size();
        // vector<int> pos;
        // vector<int> neg;
        // // vector<int> result;

        // for (int i = 0; i < n; i++) {
        //     if (nums[i] > 0) {
        //         pos.push_back(nums[i]);
        //     } else {
        //         neg.push_back(nums[i]);
        //     }
        // }
        // // for (int i = 0; i < n / 2; i++) {
        // //     result.push_back(pos[i]);
        // //     result.push_back(neg[i]);
        // // }
        // int k = n / 2;
        // // nums.resize(k);
        // nums.clear();
        // for (int i = 0; i < k; i++) {
        //     nums.push_back(pos[i]);
        //     nums.push_back(neg[i]);
        // }
        // return nums;

        // ===== Better solutiom==== TC->O(N) SC->O(N)
        int n = nums.size();
        vector<int> result(n, 0);
        int posIndex = 0, negIndex = 1;
        for (int i = 0; i < n; i++) {
            if (nums[i] < 0) {
                result[negIndex] = nums[i];
                negIndex += 2;
            } else {
                result[posIndex] = nums[i];
                posIndex += 2;
            }
        }
        return result;
    }
};