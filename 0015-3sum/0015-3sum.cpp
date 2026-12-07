class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        vector<vector<int>> ans;
        // int ansRindex = 0; // WRONG
        int n = nums.size();
        sort(nums.begin(), nums.end());
        int x, y, z;
        int target = 0;

        // x+y+z=0
        for (int i = 0; i < n; i++) {
            if (i > 0 && nums[i] == nums[i - 1]) {
                continue;
            }
            int x = nums[i];
            // y + z = target - x;
            int newTarget = target - x;
            int left = i + 1, right = n - 1;
            while (left < right) {

                if (nums[left] + nums[right] < newTarget) {
                    left++;
                } else if (nums[left] + nums[right] > newTarget) {
                    right--;
                } else {

                    // vector<int> temp;
                    // temp.push_back(x);
                    // temp.push_back(nums[left]);
                    // temp.push_back(nums[right]);
                    // ans.push_back(temp);
                    ans.push_back(
                        {x, nums[left], nums[right]}); // BEST APPROACH

                    left++;
                    right--;
                    // Skip duplicate left values
                    while (left < right && nums[left] == nums[left - 1]) {
                        left++;
                    }

                    // Skip duplicate right values
                    while (left < right && nums[right] == nums[right + 1]) {
                        right--;
                    }

                    // WRONG APPROACH
                    //  ans[ansRindex].push_back(x);
                    //  ans[ansRindex].push_back(nums[left]);
                    //  ans[ansRindex].push_back(nums[right]);
                    //  ansRindex++;
                }
            }
        }
        return ans;
    }
};