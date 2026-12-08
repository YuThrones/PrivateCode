// 思路就是二分，最佳答案也是一样的复杂度，不过下界取的更高更准确，代码更精简，指令更少

class Solution {
public:
    int shipWithinDays(vector<int>& weights, int days) {
        int l = 1;
        int r = std::accumulate(weights.begin(), weights.end(), 0);
        while(l < r) {
            int mid = (l + r) / 2;
            if (isOk(weights, days, mid)) {
                r = mid;
            }
            else {
                l = mid + 1;
            }
        }
        return l;
    }

    bool isOk(vector<int>& weights, int days, int maxWeight) {
        int count = 0;
        int cur = 0;
        for(int i = 0; i < weights.size(); ++i) {
            if (weights[i] > maxWeight) {
                return false;
            }
            if (weights[i] + cur > maxWeight) {
                ++count;
                cur = weights[i];
            }
            else {
                cur += weights[i];
            }
            if (count > days) {
                return false;
            }
        }
        if (cur > 0) {
            ++count;
        }
        return count <= days;
    }
};

class Solution {
public:
    int capacity(vector<int>& weights,long long limit){
        int currday=1;
        long long currwt=0;

        for(auto ele:weights){
            if(currwt+ele<=limit) currwt+=ele;
            else {
                currday+=1;
                currwt=ele;
            }
        }

        return currday;
    }

    int shipWithinDays(vector<int>& weights, int days) {

        long long low=*max_element(weights.begin(),weights.end()),high=accumulate(weights.begin(),weights.end(),0);

        int ans;
 
        while(low<=high){
            long long mid=(low+high)/2;
            
            int num_days=capacity(weights,mid);

            if(num_days<=days){
                ans=mid;
                high=mid-1;
            }

            else low=mid+1;

        }

        return ans;
        
    }
};