class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        vector<int> cur(n, 0);
        for(int i = 0; i < n; ++i) {
            vector<int> temp(n, 0);
            for(int j = 0; j < n; ++j) {
                int left = j > 0 ? cur[j - 1] : INT_MAX;
                int mid = cur[j];
                int right = j < n - 1 ? cur[j + 1] : INT_MAX;
                temp[j] = min(min(left, mid), right) + matrix[i][j];
            }
            cur = move(temp);
        }
        return *min_element(cur.begin(), cur.end());
    }
};