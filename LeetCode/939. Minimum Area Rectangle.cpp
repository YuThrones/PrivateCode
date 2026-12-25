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

        // ---------- 1. 坐标压缩 ----------
        // xs / ys：去重、升序排列后的真实坐标。
        // rank 就是"真实坐标在 xs/ys 里的下标"，范围 0..nx-1 / 0..ny-1。
        vector<int> xs, ys;
        xs.reserve(n); ys.reserve(n);
        for (auto& p : points) {
            xs.push_back(p[0]);
            ys.push_back(p[1]);
        }
        sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end());
        sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
        int nx = xs.size(), ny = ys.size();

        // 真实坐标 -> rank
        auto getX = [&](int x) { return int(lower_bound(xs.begin(), xs.end(), x) - xs.begin()); };
        auto getY = [&](int y) { return int(lower_bound(ys.begin(), ys.end(), y) - ys.begin()); };

        // ---------- 2. 每列一个 bitset ----------
        // B[c] 是长度为 ny 的位向量：第 r 位为 1 表示"第 c 列在第 r 行有点"。
        // ny <= n <= 200，所以每个 bitset 最多 4 个 64 位字。
        int W = (ny + 63) / 64;                       // 每个 bitset 需要多少个 64 位字
        vector<vector<unsigned long long>> B(nx, vector<unsigned long long>(W, 0));
        for (auto& p : points) {
            int c = getX(p[0]);
            int r = getY(p[1]);
            B[c][r >> 6] |= 1ULL << (r & 63);         // 第 r 位置 1
        }

        // 每列的点数；少于 2 个点的列不可能参与矩形
        vector<int> cnt(nx, 0);
        for (int c = 0; c < nx; ++c)
            for (int w = 0; w < W; ++w)
                cnt[c] += __builtin_popcountll(B[c][w]);

        // 全局最小行距：任意两行真实 y 之差的下界。
        // 因为相邻行的差都 >= minGap，跨多行的差只会更大。
        long long minGap = LLONG_MAX;
        for (int r = 1; r < ny; ++r)
            minGap = min(minGap, (long long)ys[r] - ys[r - 1]);

        long long best = LLONG_MAX;

        // ---------- 3. 枚举列对 (a, b) ----------
        for (int a = 0; a < nx; ++a) {
            if (cnt[a] < 2) continue;                 // a 列自身不足两点，跳过
            for (int b = a + 1; b < nx; ++b) {
                if (cnt[b] < 2) continue;             // b 列不足两点，跳过
                long long dx = xs[b] - xs[a];         // 宽度（真实 x 差）

                // 剪枝：b 增大时 dx 单调增，而高度至少是 minGap。
                // 一旦 dx * minGap >= best，当前及后面所有 b 都不可能更优。
                if (minGap != LLONG_MAX && dx * minGap >= best) break;

                // ---------- 4. 求两列公共行中"相邻两行"的最小真实高度差 ----------
                // B[a] & B[b] 的第 r 位为 1  <=>  两列在第 r 行都有点。
                // 按 rank 从小到大遍历公共行，只比较相邻公共行：
                // 公共行里任意两行的最小差一定出现在相邻的一对之间。
                int prevRank = -1;                    // 上一个公共行的 rank
                long long height = LLONG_MAX;         // 这对列能围出的最小高度
                for (int w = 0; w < W; ++w) {
                    unsigned long long m = B[a][w] & B[b][w];  // 第 w 个字的公共行
                    while (m) {
                        int r = (w << 6) + __builtin_ctzll(m); // 最低 set bit 的行 rank
                        m &= m - 1;                            // 清掉最低位
                        if (prevRank >= 0)
                            height = min(height, (long long)ys[r] - ys[prevRank]);
                        prevRank = r;
                    }
                }

                if (height != LLONG_MAX)              // 至少有两个公共行才构成矩形
                    best = min(best, dx * height);
            }
        }

        return best == LLONG_MAX ? 0 : (int)best;     // 无矩形返回 0
    }
};