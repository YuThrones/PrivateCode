// 一开始想用DP，但是发现做不出来。想用工资除以效率排序，拿一个最小的比率，但是发现光这样走不通
// DS给的思路是排序之后每个ratio都尝试一次，用贪心解决

class Solution {
public:
    double mincostToHireWorkers(vector<int>& quality, vector<int>& wage, int k) {
        vector<tuple<double, int, int>> arr;
        int n = quality.size();
        for(int i = 0; i < n; ++i) {
            double ratio = (double)(wage[i]) / (double)(quality[i]);
            arr.push_back({ratio, wage[i], quality[i]});
        }
        sort(arr.begin(), arr.end());
        double ans = DBL_MAX;
        priority_queue<int> pq;
        int sumQuality = 0;
        for(auto it : arr) {
            double ratio = get<0>(it);
            pq.push(get<2>(it));
            sumQuality += get<2>(it);
            if(pq.size() > k) {
                sumQuality -= pq.top();
                pq.pop();
            }
            if(pq.size() == k) {
                ans = min(ans, ratio * sumQuality);
            }
        }
        return ans;
    }
};