// 写了个快排没问题，不过这个数量范围确实是计数排序快

class Solution {
public:
    vector<int> sortArray(vector<int>& nums) {
        sort(nums, 0, nums.size());
        return nums;
    }

    void sort(vector<int>& nums, int begin, int end) {
        if (begin >= end) {
            return;
        }
        int leftP = 0;
        int rightP = 0;
        partition(nums, begin, end, leftP, rightP);
        sort(nums, begin, leftP + 1);
        sort(nums, rightP, end);
    }

    void partition(vector<int>& nums, int begin, int end, int& leftP, int &rightP) {
        int left = begin - 1;
        int right = end;
        int part = nums[begin];
        int index = begin;
        while(index < right && left < right) {
            if (nums[index] > part) {
                swap(nums[--right], nums[index]);
            }
            else if (nums[index] < part) {
                swap(nums[++left], nums[index]);
            }
            else {
                ++index;
            }
        }
        leftP = left;
        rightP = right;
    }
};



class Solution {
public:
    vector<int> countingSort(vector<int>& arr) {
        int n = arr.size();
        int minEle = *min_element(arr.begin(), arr.end());
        int maxEle = *max_element(arr.begin(), arr.end());

        int len = maxEle - minEle + 1;
        vector<int> count(len, 0);
        vector<int> ans(n);

        for (int i = 0; i < n; i++) {
            count[arr[i] - minEle]++;
        }

        for (int i = 1; i < len; i++) {
            count[i] += count[i - 1];
        }

        for (int i = n - 1; i >= 0; i--) {
            ans[--count[arr[i] - minEle]] = arr[i];
        }

        return ans;
    }

    vector<int> sortArray(vector<int>& nums) {
        return countingSort(nums);
    }
};