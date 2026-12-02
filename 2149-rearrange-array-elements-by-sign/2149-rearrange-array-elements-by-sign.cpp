class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums) {

        // My Brute Force solutiom
        int n = nums.size();
        vector<int> pos;
        vector<int> neg;
        // vector<int> result;

        for (int i = 0; i < n; i++) {
            if (nums[i] > 0) {
                pos.push_back(nums[i]);
            } else {
                neg.push_back(nums[i]);
            }
        }
        // for (int i = 0; i < n / 2; i++) {
        //     result.push_back(pos[i]);
        //     result.push_back(neg[i]);
        // }
        int k = n / 2;
        // nums.resize(k);
        nums.clear();
        for (int i = 0; i < k; i++) {
            nums.push_back(pos[i]);
            nums.push_back(neg[i]);
        }
        return nums;
    }
};