class Solution {
public:
    vector<vector<int>> intervalIntersection(vector<vector<int>>& fl, vector<vector<int>>& sl) {
        int fi = 0;
        int si = 0;
        int n1 = fl.size();
        int n2 = sl.size();
        vector<vector<int>> ans;
        while(fi < n1 && si < n2) {
            if(fl[fi][1] < sl[si][0]) {
                ++fi;
                continue;
            }
            else if (sl[si][1] < fl[fi][0]) {
                ++si;
                continue;
            }
            int start = max(sl[si][0], fl[fi][0]);
            int end = min(sl[si][1], fl[fi][1]);
            ans.push_back({start, end});
            if (fl[fi][1] < sl[si][1]) {
                ++fi;
            }
            else {
                ++si;
            }
        }
        return ans;
    }
};