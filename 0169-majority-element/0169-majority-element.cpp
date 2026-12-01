class Solution {
public:
    int majorityElement(vector<int>& nums) {
// Boyer–Moore Majority Vote Algorithm
        int n = nums.size();
        int count=0;
        int candidate;

        for(int i=0;i<n;i++){
            if(count==0){
                candidate=nums[i];
                count=1;
            }
            else if(candidate==nums[i]){
                count++;
            }
            else{
                count--;
            }

        }
        return candidate;
    }
};