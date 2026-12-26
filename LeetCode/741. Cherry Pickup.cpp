// 顺着题目思路想做不出来，这道题要把左上到右下，然后右下到左上的思路，转变成
// 两个人同时从左上到右下，算出他们加起来的最大值
// 所以用k表示他们走了几步，x1和x2表示他们当前横坐标，这样纵坐标可以用k-x1和k-x2算出来
// 如果他们两个在同一个格子，那么grid[x][y]只加一次，保证不会重复拿

class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        if (n == 0 || grid[0][0] == -1) return 0;

        const int NEG = -1e9;
        vector<vector<vector<int>>> dp(
            2*n-1, vector<vector<int>>(n, vector<int>(n, NEG))
        );

        dp[0][0][0] = grid[0][0];

        for (int k = 1; k <= 2*n-2; ++k) {
            int lo = max(0, k - (n - 1));
            int hi = min(k, n - 1);

            for (int i = lo; i <= hi; ++i) {
                for (int j = lo; j <= hi; ++j) {
                    int y1 = k - i;
                    int y2 = k - j;
                    if (grid[i][y1] == -1 || grid[j][y2] == -1) continue;

                    int best = NEG;
                    for (int pi = i-1; pi <= i; ++pi) {
                        for (int pj = j-1; pj <= j; ++pj) {
                            if (pi < 0 || pj < 0 || pi >= n || pj >= n) continue;
                            best = max(best, dp[k-1][pi][pj]);
                        }
                    }
                    if (best == NEG) continue;

                    int gain = grid[i][y1];
                    if (i != j) gain += grid[j][y2];

                    dp[k][i][j] = best + gain;
                }
            }
        }

        return max(0, dp[2*n-2][n-1][n-1]);
    }
};

// 最佳答案关键把vector去掉了，复杂度是不变的，但是常数优化很多

// ============================================================
// LeetCode 741. Cherry Pickup
// ============================================================
//
// 【问题转化】
// 去程 (0,0)->(n-1,n-1) + 回程 (n-1,n-1)->(0,0)。把回程路径反转，
// 等价于两条同时从 (0,0) 走到 (n-1,n-1) 的单调（右/下）路径，
// 求两条路径覆盖的樱桃总数最大，同一格只计一次。
//
// 【同步走】
// 两条路径长度相同，都是 2n-2 步。让两个 walker 同步前进：
// 第 t 步时，walker 满足 r + c = t。
// 若 walker1 在第 r1 行，则它在 (r1, t-r1)；
// 若 walker2 在第 r2 行，则它在 (r2, t-r2)。
// 两人同一格 <=> r1 == r2（因为 t 相同 => 行列都相同）。
//
// 【状态】
// dp[t][r1][r2] = 第 t 步，两人行坐标为 r1, r2 时的最大樱桃数。
// 只依赖 t-1，故只保留两层滚动。
//
// 【对称性】
// 两条路径可互换，故只算规范槽 r1 <= r2（上三角），状态数减半。
//
// 【哨兵 + 非规范槽】
// 行列索引整体 +1，index 0 恒为 NEG，于是前驱访问无需边界判断。
// 非规范槽（r1 > r2）从不写入，恒为 NEG，天然等价于"不可达"，
// 从而前驱组合里那些落在下三角的项自动被排除。
//
// 【复杂度】时间 O(n^3)，空间 O(n^2)，实际 n <= 50 时 ~21KB 驻 L1。
// ============================================================

#ifdef LC_DEBUG
// 调试模式：保留 sanitizer，便于本地查 bug
#define KN static
#define KT static
#else
// 提交模式：热函数关掉 ASan/UBSan，避免每次数组访问的检查开销；
// noinline 确保不会被内联到未豁免的调用者里，豁免边界清晰；
// KT 额外开 AVX2，让"清空整层"的循环向量化。
#define KN __attribute__((noinline, no_sanitize("address", "undefined"))) static
#define KT __attribute__((noinline, no_sanitize("address", "undefined"), \
                         target("popcnt,bmi,bmi2,lzcnt,avx2"))) static
#endif

namespace {

constexpr int MAXN = 52;        // n <= 50，留哨兵行/列 + 余量
constexpr int NEG  = -1000000;  // 不可达；足够负，加法后仍 < 0

// 滚动数组：
//   dp741[t & 1]     存第 t 步的状态
//   dp741[(t-1) & 1] 存第 t-1 步的状态
// 行列索引都 +1 做哨兵：index 0 恒为 NEG。
// 只写规范槽 r1 <= r2（映射到 [r1+1][r2+1]）。
int dp741[2][MAXN][MAXN];

}  // namespace

KT int kern(const vector<int>* g, int n) {
    // 起点是荆棘，直接无解
    if (n == 0 || g[0][0] < 0) return 0;

    // 初始化两层为 NEG
    for (int layer = 0; layer < 2; ++layer)
        for (int a = 0; a < MAXN; ++a)
            for (int b = 0; b < MAXN; ++b)
                dp741[layer][a][b] = NEG;

    // t = 0：两人都在 (0,0)；+1 偏移避开哨兵
    dp741[0][1][1] = g[0][0];

    // 逐步推进到 t = 2n-2
    for (int t = 1; t <= 2 * n - 2; ++t) {
        int (*C)[MAXN] = dp741[t & 1];        // 当前层（写）
        int (*P)[MAXN] = dp741[(t - 1) & 1];  // 上一层（读）

        // 清空当前层；连续写，AVX2 下会向量化
        for (int a = 0; a < MAXN; ++a)
            for (int b = 0; b < MAXN; ++b)
                C[a][b] = NEG;

        // 第 t 步时合法行坐标 r 的范围：
        //   r >= 0                (行下界)
        //   r <= n-1              (行上界)
        //   t - r >= 0            (列 >= 0)
        //   t - r <= n-1          (列 <= n-1)
        // 后两条合并为 t-(n-1) <= r <= t
        int lo = max(0, t - (n - 1));
        int hi = min(t, n - 1);

        for (int r1 = lo; r1 <= hi; ++r1) {
            int v1 = g[r1][t - r1];
            if (v1 < 0) continue;  // walker1 踩荆棘（荆棘值 = -1）

            for (int r2 = r1; r2 <= hi; ++r2) {  // 对称性：只算 r1 <= r2
                int v2 = g[r2][t - r2];
                if (v2 < 0) continue;  // walker2 踩荆棘

                // 每个 walker 上一步：同一行（右移）或上一行（下移）
                // 前驱组合 (pi, pj) ∈ {r1-1, r1} × {r2-1, r2}
                //
                // 用 +1 哨兵索引表示：
                //   P[r1+1][r2+1]  <->  (r1,   r2)
                //   P[r1  ][r2+1]  <->  (r1-1, r2)
                //   P[r1+1][r2  ]  <->  (r1,   r2-1)
                //   P[r1  ][r2  ]  <->  (r1-1, r2-1)
                //
                // 落在下三角（r1 > r2）的是非规范槽，从未被写入、恒为 NEG，
                // 自然被 max 排除。特别地 r1 == r2 时 P[r1+1][r2] 就是
                // 这种下三角槽，等价于"该前驱不可达"，无需显式特判。
                int best = P[r1 + 1][r2 + 1];
                best = max(best, P[r1    ][r2 + 1]);
                best = max(best, P[r1 + 1][r2    ]);
                best = max(best, P[r1    ][r2    ]);

                if (best < 0) continue;  // 四个前驱全部不可达

                // 两人同格（r1 == r2，且 t 相同 => 行列都相同）只计一次
                int gain = v1 + (r1 == r2 ? 0 : v2);

                // 写规范槽（+1 偏移）
                C[r1 + 1][r2 + 1] = best + gain;
            }
        }
    }

    // 终点：t = 2n-2，两人都在 (n-1, n-1)，对应索引 [n][n]
    int ans = dp741[(2 * n - 2) & 1][n][n];
    return ans < 0 ? 0 : ans;
}

class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        return kern(grid.data(), (int)grid.size());
    }
};