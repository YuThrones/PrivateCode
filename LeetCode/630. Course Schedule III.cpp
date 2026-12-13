// 一开始理解错题意了，还以为要用线段树
// 其实跟其他的日程管理题目一样，还是以截止日期排序然后贪心就行

class Solution {
public:
    int scheduleCourse(vector<vector<int>>& courses) {
        sort(courses.begin(), courses.end(), [](vector<int>&a, vector<int>&b) {
            return a[1] < b[1];
        });
        int n = courses.size();
        priority_queue<int> pq;
        int total = 0;
        for(int i = 0; i < n; ++i) {
            total += courses[i][0];
            pq.push(courses[i][0]);
            if (total > courses[i][1]) {
                total -= pq.top();
                pq.pop();
            }
        }
        return pq.size();
    }
};