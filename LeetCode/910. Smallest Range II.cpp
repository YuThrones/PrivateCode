class Solution {
public:
    int smallestRangeII(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int ans = nums.back() - nums.front();
        for(int i = 0; i < nums.size(); ++i) {
            int large = nums.back() - k;
            large = max(large, nums[i] + k);
            int small = nums.front() + k;
            if (i + 1 < nums.size()) {
                small = min(small, nums[i + 1] - k);
            }
            ans = min(ans, large - small);
        }
        return ans;
    }
};