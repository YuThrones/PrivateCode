// 能做出来，不过dfs多一个函数调用，最佳答案用bfs更快
class Solution {
public:
    int numEnclaves(vector<vector<int>>& grid) {
        int ans = 0;
        int m = grid.size();
        int n = grid[0].size();
        for(int row = 0; row < m; ++row) {
            for(int col = 0; col < n; ++col) {
                auto ret = dfs(grid, row, col);
                if (ret.first > 0) {
                    ans += ret.second;
                }
            }
        }
        return ans;
    }

    pair<int, int> dfs(vector<vector<int>>& grid, int row, int col) {
        int m = grid.size();
        int n = grid[0].size();
        if(row < 0 || col || col < 0 || row >= m || col >= n || grid[row][col] != 1) {
            return {0, 0};
        }
        pair<int, int> ret = {0, 1};
        if (row == 0 || col == 0 || row == m - 1 || col == n - 1) {
            ret.first = 1;
        }
        grid[row][col] = 2;
        vector<pair<int, int>> dir = {
            {0, -1}, {0, 1}, {1, 0}, {-1, 0}
        };
        for(auto& d : dir) {
            int nr = row + d.first;
            int nc = col + d.second;
            auto sub = dfs(grid, nr, nc);
            if (sub.second > 0) {
                ret.second += sub.second;
                ret.first |= sub.first;
            }
        }
        return ret;
    }
};


class Solution {
public:
    int numEnclaves(std::vector<std::vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        std::vector<int> queue;

        auto enqueue = [&](int r, int c) {
            if (grid[r][c] == 1) {
                grid[r][c] = 0;
                queue.push_back(r * n + c);
            }
        };

        for (int r = 0; r < m; ++r) {
            enqueue(r, 0);
            enqueue(r, n - 1);
        }
        for (int c = 0; c < n; ++c) {
            enqueue(0, c);
            enqueue(m - 1, c);
        }

        for (std::size_t head = 0; head < queue.size(); ++head) {
            int r = queue[head] / n;
            int c = queue[head] % n;
            if (r > 0) enqueue(r - 1, c);
            if (r + 1 < m) enqueue(r + 1, c);
            if (c > 0) enqueue(r, c - 1);
            if (c + 1 < n) enqueue(r, c + 1);
        }

        int answer = 0;
        for (const auto& row : grid) {
            for (int cell : row) {
                answer += cell;
            }
        }
        return answer;
    }
}; 