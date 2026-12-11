class Solution {
public:
    vector<int> findSmallestSetOfVertices(int n, vector<vector<int>>& edges) {
        vector<int> ans;
        vector<bool> reach(n, false);
        for(int i = 0; i < edges.size(); ++i) {
            reach[edges[i][1]] = true;
        }
        for(int i = 0; i < n; ++i) {
            if (!reach[i]) {
                ans.push_back(i);
            }
        }
        return ans;
    }
};