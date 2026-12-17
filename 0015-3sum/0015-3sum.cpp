class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {

        // -------------- GPT SET APPROACH -------------
        // vector<vector<int>> ans;
        // int n = nums.size();

        // // Store unique triplets
        // set<vector<int>> uniqueTriplets;

        // for (int i = 0; i < n; i++) {

        //     unordered_set<int> mpp;

        //     for (int j = i + 1; j < n; j++) {

        //         int x = nums[i];
        //         int y = nums[j];

        //         int z = 0 - (x + y);

        //         // Check whether required third element exists
        //         if (mpp.find(z) != mpp.end()) {

        //             // Sort only the triplet, NOT the input array
        //             vector<int> temp = {x, y, z};
        //             sort(temp.begin(), temp.end());

        //             uniqueTriplets.insert(temp);
        //         }

        //         // Store current element
        //         mpp.insert(y);
        //     }
        // }

        // // Convert set of unique triplets into answer
        // for (auto triplet : uniqueTriplets) {
        //     ans.push_back(triplet);
        // }

        // return ans;

        // ----------My Solution With HashMap --------
        // vector<vector<int>> ans;
        // int n = nums.size();
        // int target = 0;
        // unordered_map<int, int> mpp;
        // for (int i = 0; i < n; i++) {
        //     int x = nums[i];
        //     if (mpp.find(x) != mpp.end()) {
        //         continue;
        //     }
            
        //     int newTarget = target - x;
        //     for (int j = 0; j < n; j++) {
        //         if (i == j) {
        //             continue;
        //         }
        //         int y = nums[j];
        //         int z = newTarget - y; // z->moreNeeded
        //         if (mpp.find(z) != mpp.end()) {
        //             ans.push_back({x, y, z});
        //         }
        //         mpp[y] = j;
        //     }
        //     mpp[x] = i;
        // }
        // return ans;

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