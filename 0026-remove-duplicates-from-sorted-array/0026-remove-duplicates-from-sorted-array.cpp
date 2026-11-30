class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        // FOR BRUTE FORCE - DEFINE a set data structure and iterate array and
        // start putting it in set and a set can only have distinct element
        // O(N logN + N)->TC
        // O(N)->SC
        // int n = nums.size();

        // set<int> temp;
        // for (int i = 0; i < n; i++) {
        //     temp.insert(nums[i]);
        // }
        // int index = 0;
        // for (int val : temp) {
        //     nums[index] = val;
        //     index++;
        // }

        // OPTIMAL SOLUTION - 2 pointer TC->O(N),SC->O(1)
        int n = nums.size();
        int j = 0;
        for (int i = 1; i < n; i++) { 
            if (nums[j] != nums[i]) {

                nums[j + 1] = nums[i];
                j++;
            }
        }

        return j + 1;
    }
};