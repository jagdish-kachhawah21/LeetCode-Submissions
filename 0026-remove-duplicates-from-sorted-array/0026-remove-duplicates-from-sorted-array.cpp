class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        // FOR BRUTE FORCE - DEFINE a set data structure and iterate array and
        // start putting it in set and a set can only have distinct element
        int n = nums.size();

        set<int> temp;
        for (int i = 0; i < n; i++) {
            temp.insert(nums[i]);
        }
        int index = 0;
        for (int val : temp) {
            nums[index] = val;
            index++;
        }

        return temp.size();
    }
};