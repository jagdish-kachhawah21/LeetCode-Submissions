class Solution {
public:
    int missingNumber(vector<int>& nums) {
        // MY BRUTE FORCE SOLUTION
        int n = nums.size();
        int result;

        for (int i = 0; i <= n; i++) {
            bool found = false;

            for (int j = 0; j < n; j++) {

                if (nums[j] == i) {
                    found = true;
                    break;
                }
            }
            if (found == false) {
                // result=i;
                return i;
            }
        }
        return -1;
    }
};