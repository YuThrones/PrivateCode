// 取同列的两个点，然后找两个同行的，能过，但是有点慢

class Solution {
public:
    int minAreaRect(vector<vector<int>>& points) {
        vector<vector<vector<int>>> xa(40001, vector<vector<int>>());
        vector<vector<vector<int>>> ya(40001, vector<vector<int>>());
        for(auto& point : points) {
            xa[point[0]].push_back(point);
            ya[point[1]].push_back(point);
        }
        int ans = INT_MAX;
        for(auto& point : points) {
            int x = point[0];
            for(int i = 0; i < xa[x].size(); ++i) {
                int y1 = xa[x][i][1];
                if(ya[y1].size() < 2) {
                    continue;
                }
                for(int j = i + 1; j < xa[x].size(); ++j) {
                    int y2 = xa[x][j][1];
                    if(ya[y2].size() < 2) {
                        continue;
                    }
                    for(int k = 0; k < ya[y1].size(); ++k) {
                        if (ya[y1][k][0] == x) {continue;}
                        for(int l = 0; l < ya[y2].size(); ++l) {
                            if(ya[y2][l][0] == x) {continue;}
                            if(ya[y1][k][0] == ya[y2][l][0]) {
                                ans = min(ans, abs(y2 - y1) * abs(ya[y1][k][0] - x));
                            }
                        }
                    }
                }
            }
            xa[x].clear();
        }
        if (ans == INT_MAX) {
            return 0;
        }
        return ans;
    }
};

// 任取两个点当对角线，更快一点，不需要那么大数组
class Solution {
public:
    int minAreaRect(vector<vector<int>>& points) {
        unordered_set<long long> s;
        for (auto& p : points)
            s.insert((long long)p[0] * 40001 + p[1]);

        int n = points.size(), ans = INT_MAX;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int x1 = points[i][0], y1 = points[i][1];
                int x2 = points[j][0], y2 = points[j][1];
                if (x1 == x2 || y1 == y2) continue;          // 同一行/列不能当对角
                if (s.count((long long)x1 * 40001 + y2) &&
                    s.count((long long)x2 * 40001 + y1)) {
                    ans = min(ans, abs(x1 - x2) * abs(y1 - y2));
                }
            }
        }
        return ans == INT_MAX ? 0 : ans;
    }
};

// 最佳答案的解法用AI改成注释版本
class Solution {
public:
    int minAreaRect(vector<vector<int>>& points) {
        int n = points.size();
        if (n < 4) return 0;

        // ===== 第 0 步：准备 xs / ys 两个"去重排序后的坐标表" =====
        vector<int> xs, ys;
        for (auto& p : points) {
            xs.push_back(p[0]);
            ys.push_back(p[1]);
        }
        // sort：从小到大排序
        sort(xs.begin(), xs.end());
        sort(ys.begin(), ys.end());
        // unique：把相邻重复的挪到后面，返回"不重复部分"的末尾
        // erase：把末尾那些重复的删掉。这两行合起来 = 去重
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());

        int nx = xs.size(); // 不同 x 的个数
        int ny = ys.size(); // 不同 y 的个数

        // ===== 第 1 步：真实坐标 -> rank（下标） =====
        // 坐标范围 0..40000，开 40001 的数组直接当查表用。
        // rankX[x] = x 在 xs 里的下标；rankY[y] = y 在 ys 里的下标。
        vector<int> rankX(40001, -1), rankY(40001, -1);
        for (int i = 0; i < nx; ++i) rankX[xs[i]] = i;
        for (int i = 0; i < ny; ++i) rankY[ys[i]] = i;

        // ===== 第 2 步：每列一个 bitset =====
        // 每个 bitset 有 ny 位，第 r 位 = 1 表示"这一列在第 r 行有点"。
        // 64 位一个字，所以需要 W 个字。
        int W = (ny + 63) / 64;
        vector<vector<unsigned long long>> B(
            nx, vector<unsigned long long>(W, 0));

        for (auto& p : points) {
            int c = rankX[p[0]]; // 列 rank
            int r = rankY[p[1]]; // 行 rank
            // r / 64 决定第几个字，r % 64 决定字内第几位
            B[c][r >> 6] |= (1ULL << (r & 63));
        }

        // 每列有多少个点（数 bitset 里 1 的个数）
        vector<int> cnt(nx, 0);
        for (int c = 0; c < nx; ++c)
            for (int w = 0; w < W; ++w)
                cnt[c] += __builtin_popcountll(B[c][w]);

        // 全局最小行距：相邻真实 y 的最小差
        long long minGap = LLONG_MAX;
        for (int r = 1; r < ny; ++r)
            minGap = min(minGap, (long long)ys[r] - ys[r - 1]);

        long long best = LLONG_MAX;

        // ===== 第 3 步：枚举两列 =====
        for (int a = 0; a < nx; ++a) {
            if (cnt[a] < 2) continue;
            for (int b = a + 1; b < nx; ++b) {
                if (cnt[b] < 2) continue;
                long long dx = xs[b] - xs[a];

                // 剪枝
                if (minGap != LLONG_MAX && dx * minGap >= best) break;

                // ===== 第 4 步：两列 bitset 求交，扫公共行 =====
                int prevRank = -1;
                long long height = LLONG_MAX;
                for (int w = 0; w < W; ++w) {
                    unsigned long long m = B[a][w] & B[b][w];
                    while (m) {
                        int r = (w << 6) + __builtin_ctzll(m);
                        m &= m - 1;
                        if (prevRank >= 0)
                            height = min(height, (long long)ys[r] - ys[prevRank]);
                        prevRank = r;
                    }
                }

                if (height != LLONG_MAX)
                    best = min(best, dx * height);
            }
        }

        return best == LLONG_MAX ? 0 : (int)best;
    }
};