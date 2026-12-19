// 这题用递归超了，ai说用bfs也能做，不过最佳答案是DP，比较巧妙
// 临界点是要么过了之后回头，要么差一步超过，然后回头微调
// 关键在于微调的时候，因为速度变成1或者-1，等价于从0开始走一段距离，可以利用之前DP结果

class Solution {
public:
    int racecar(int target) {
        // dp[t] = 从位置 0、速度 1 出发，到达位置 t 所需的最少指令数
        vector<int> dp(target + 1, INT_MAX);
        dp[0] = 0;  // 已经在 0，0 步

        for (int t = 1; t <= target; t++) {

            // 找最小的 n，使得连续加速 n 次后
            // 走过的距离 2^n - 1 >= t
            int n = 1;
            while ((1 << n) - 1 < t) {
                n++;
            }

            // ---------- Case 1: 正好到达 ----------
            // 如果 2^n - 1 == t，连续加速 n 次刚好到 t
            if ((1 << n) - 1 == t) {
                dp[t] = n;
                continue;
            }

            // ---------- Case 2: 冲过头再回来 ----------
            // 此时 2^n - 1 > t，先用 n 次加速冲到 2^n - 1
            // 超过目标 remaining = (2^n - 1) - t
            // 然后执行一次 R，速度变成 -1，方向反过来
            // 从 2^n - 1 以速度 -1 往回走 remaining 距离
            // 这等价于“从 0 以速度 1 走 remaining”，即 dp[remaining]
            // 总步数 = n 次加速 + 1 次 R + dp[remaining]
            int remaining = (1 << n) - 1 - t;
            dp[t] = n + 1 + dp[remaining];

            // ---------- Case 3: 冲到一半，先反向一次，再继续 ----------
            // 有些最优解不是“一路冲到最远再回来”，而是：
            //   1) 加速 n-1 次，到达 P1 = 2^(n-1) - 1，速度 2^(n-1)
            //   2) R，速度变成 -1
            //   3) 加速 m 次，往回走 2^m - 1，到达 P2 = P1 - (2^m - 1)
            //   4) R，速度变成 1
            //   5) 从 P2 以速度 1 出发，用最优策略到达 t
            //
            // 从 P2 到 t 的距离是 rest = t - P2
            // 等价于从 0 以速度 1 走 rest，即 dp[rest]
            //
            // 总步数 = (n-1) 加速 + 1 次 R + m 加速 + 1 次 R + dp[rest]
            //        = (n-1) + 1 + m + 1 + dp[rest]
            for (int m = 0; m < n - 1; m++) {

                // P2 = P1 - (2^m - 1)
                //    = (2^(n-1) - 1) - (2^m - 1)
                // 也就是“净前进的距离”
                int distance =
                    (1 << (n - 1)) - 1 -
                    ((1 << m) - 1);

                // 从 P2 到 t 还需要走的距离
                int rest = t - distance;

                // (n-1) 次加速 + 1 次 R + m 次加速 + 1 次 R
                int steps = (n - 1) + 1 + m + 1;

                dp[t] = min(dp[t], steps + dp[rest]);
            }
        }

        return dp[target];
    }
};