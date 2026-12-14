class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int minK = 1;
        int maxK = *std::max_element(piles.begin(), piles.end());
        while(minK < maxK) {
            int mid = (minK + maxK) / 2;
            int tempH = cal(piles, mid);
            if(tempH > h) {
                minK = mid + 1;
            }
            else {
                maxK = mid;
            }
        }
        return minK;
    }

    int cal(vector<int>& piles, int k) {
        int ans = 0;
        for(int p : piles) {
            ans += (p + k - 1) / k;
        }
        return ans;
    }
};