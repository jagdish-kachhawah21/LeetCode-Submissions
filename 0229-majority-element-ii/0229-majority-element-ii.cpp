class Solution {
public:
    vector<int> majorityElement(vector<int>& nums) {
                // Boyer–Moore Majority Vote Algorithm

        int n = nums.size();

        vector<int> result;

        int count1 = 0;
        int count2 = 0;

        int candidate1 =INT_MIN;
        int candidate2 = INT_MIN;

        for (int i = 0; i < n; i++) {
            if (count1 > 0 && nums[i] == candidate1) {
                count1++;
            } else if (count2 > 0 && nums[i] == candidate2) {
                count2++;
            } else if (count1 == 0 && nums[i] != candidate2) {
                candidate1 = nums[i];
                count1 = 1;
            } else if (count2 == 0 && nums[i] != candidate1) {
                candidate2 = nums[i];
                count2 = 1;
            } else {
                count1--;
                count2--;
            }
        }

        int threshold = n / 3;
        count1 = 0;
        count2 = 0;

        for (int i = 0; i < n; i++) {
            if (nums[i] == candidate1) {
                count1++;
            } else if (nums[i] == candidate2) {
                count2++;
            }
        }
        if (count1 > threshold) {
            result.push_back(candidate1);
        }
        if (count2 > threshold) {
            result.push_back(candidate2);
        }

        return result;
    }
};
