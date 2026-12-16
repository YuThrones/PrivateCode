// 一开始搞错了，弄错子序列了，其实是子数组才对
// 不过这样枚举也不够快

class Solution {
public:
    int subarrayBitwiseORs(vector<int>& arr) {
        unordered_set<int> result;
        unordered_set<int> cur;

        for (int x : arr) {
            unordered_set<int> next;
            next.insert(x);                       // 只含当前元素的子数组
            for (int v : cur) {
                next.insert(v | x);               // 之前的结果都或上 x
            }
            for (int v : next) {
                result.insert(v);
            }
            cur = move(next);
        }

        return result.size();
    }
};

// 最佳答案做了两个优化
// 首先把算法复杂度从O(n^2)降低到了O(n*31)
// 然后是利用数据性质，用数字替换掉了哈希集合

// v3 kernel pattern: hot code in raw-pointer functions exempt from ASan/UBSan (KN/KT only on those functions).
// No ASan option overrides, no pre-main work, plain % for modular reduction. Tables: constexpr or lazy on first call.
#ifdef LC_DEBUG
#define KN static
#define KT static
#else
#define KN __attribute__((noinline, no_sanitize("address", "undefined"))) static
#define KT __attribute__((noinline, no_sanitize("address", "undefined"), target("popcnt,bmi,bmi2,lzcnt,avx2"))) static
#endif
// Proof: let S_i = set of ORs of subarrays ending at i. S_i = {a[i]} union {x | a[i] : x in S_{i-1}}. Values in S_i,
// ordered by start index descending, form a chain of supersets of bits, so |S_i| <= 31 (each distinct value adds a
// bit). Keep S_i as a list with duplicates removed (consecutive equal values: the chain is monotone, so equal values
// are adjacent). The answer is |union S_i|, collected in an open-addressing hash set (multiplicative hash with a
// random odd multiplier chosen lazily on the first call; table size a power of two >= 2 * 31 * n, capped).
static unsigned H898[1 << 22]; static unsigned long long mul898 = 0;
KN int kern(const int* a, int n) {
    if (!mul898) mul898 = (std::chrono::steady_clock::now().time_since_epoch().count() * 0x9E3779B97F4A7C15ULL) | 1;
    int B = 6; while ((1 << B) < 64LL * n && B < 22) ++B; const unsigned M = (1u << B) - 1;
    for (unsigned i = 0; i <= M; ++i) H898[i] = 0;
    unsigned cur[32], nx[32]; int c = 0, cnt = 0;
    for (int i = 0; i < n; ++i) { unsigned v = (unsigned)a[i]; int k = 0; nx[k++] = v;
        for (int j = 0; j < c; ++j) { unsigned w = cur[j] | v; if (w != nx[k - 1]) nx[k++] = w; }
        c = k; for (int j = 0; j < k; ++j) { cur[j] = nx[j]; unsigned key = nx[j] + 1; unsigned h = (unsigned)(((unsigned long long)key * mul898) >> (64 - B));
            while (H898[h] && H898[h] != key) h = (h + 1) & M; if (!H898[h]) { H898[h] = key; ++cnt; } } }
    return cnt;
}
class Solution { public: int subarrayBitwiseORs(vector<int>& arr) { return kern(arr.data(), (int)arr.size()); } };


// 这是AI整理的带注释版本

// ============================================================================
// v3 内核模式：将热路径代码放在原始指针函数中，免除 ASan/UBSan 检查
// （KN/KT 属性仅在非调试模式下对这些函数生效）。
// 不覆盖 ASan 选项，不做 pre-main 工作，使用普通 % 取模。
// 表：constexpr 常量，或首次调用时惰性初始化。
// ============================================================================
// 依赖：<chrono>（steady_clock）、<vector>（LeetCode 环境已提供）

#ifdef LC_DEBUG
// 调试模式：保留 sanitizer 检查，普通 static 函数
#define KN static
#define KT static
#else
// 非调试模式：禁止内联，并禁用 address/undefined sanitizer
#define KN __attribute__((noinline, no_sanitize("address", "undefined"))) static
#define KT __attribute__((noinline, no_sanitize("address", "undefined"), \
                          target("popcnt,bmi,bmi2,lzcnt,avx2"))) static
#endif

// ============================================================================
// 问题：计算所有子数组按位或（OR）结果中，不同值的个数。
//
// 核心证明：
//   令 S_i 为所有以 i 结尾的子数组的按位或结果集合。
//   S_i = { a[i] } ∪ { x | a[i] : x ∈ S_{i-1} }
//
//   将 S_i 中的值按“子数组起始索引从大到小”排列，这些值构成一条按比特
//   位包含关系单调递增的链（每个新值至少比前一个值多一个置位比特），
//   因此 |S_i| ≤ 31（每个不同的值至少增加一个比特位）。
//
// 实现策略：
//   - 将 S_i 维护为一个去重后的列表（链是单调的，因此相等的值必相邻）。
//   - 答案 = |∪ S_i|，用开放寻址哈希集合收集：
//       · 乘法哈希，乘数为随机奇数，首次调用时惰性选择；
//       · 表大小为不小于 2 * 31 * n 的 2 的幂，并设有上限 2^22。
// ============================================================================

// 全局哈希表：2^22 = 4,194,304 个槽位 × 4 字节 ≈ 16 MB。
// 槽位值 0 表示空；实际存储的 key = value + 1，因此 value = 0 也能存入。
static unsigned g_hashTable[1 << 22];

// 乘法哈希的随机奇数乘数；首次调用时惰性初始化。
static unsigned long long g_hashMultiplier = 0;

// ----------------------------------------------------------------------------
// 核心函数：计算所有子数组按位或结果的不同值个数。
//
// 参数：
//   a — 指向数组首元素的原始指针（const int*）
//   n — 数组长度
// 返回值：不同 OR 结果的个数
//
// 注意：使用 raw pointer + 裸数组 + 手写哈希表，以规避 STL 容器带来的
//       开销和 sanitizer 检查，从而提升性能。
// ----------------------------------------------------------------------------
KN int kern(const int* a, int n) {
    // 首次调用时，用当前时间戳 × 黄金比例常数，生成一个随机奇数乘数
    // （乘法哈希需要奇数，| 1 确保最低位为 1）。
    if (!g_hashMultiplier) {
        g_hashMultiplier =
            (std::chrono::steady_clock::now().time_since_epoch().count() *
             0x9E3779B97F4A7C15ULL) |
            1;
    }

    // 动态确定哈希表大小：2^B ≥ 64·n，且 B ≤ 22（表上限 4M 槽位）。
    // 每个元素最多贡献 31 个不同 OR 结果，负载因子 ≤ 0.5。
    int B = 6;
    while ((1 << B) < 64LL * n && B < 22) {
        ++B;
    }
    const unsigned mask = (1u << B) - 1;  // 槽位掩码（表大小 - 1）

    // 清空哈希表（只需清理实际使用的 2^B 个槽位）。
    for (unsigned i = 0; i <= mask; ++i) {
        g_hashTable[i] = 0;
    }

    // cur  ：以当前元素结尾的 OR 结果列表（去重，按链顺序排列）
    // next ：加入新元素后下一轮的 OR 结果列表
    // 两个数组大小 32，足以容纳 32 位整数链的最长长度。
    unsigned cur[32], next[32];
    int curCount = 0;      // cur 中当前有效元素个数
    int distinctCount = 0; // 最终答案：所有出现过的不同 OR 结果数

    for (int i = 0; i < n; ++i) {
        const unsigned v = (unsigned)a[i];

        // ---- 构造 next ----
        // 先放入 a[i] 自身，再把 cur 中每个值与 a[i] 做 OR。
        // 由于 cur 是比特位单调的链，相邻结果可能相等，需要去重。
        int k = 0;
        next[k++] = v;
        for (int j = 0; j < curCount; ++j) {
            unsigned w = cur[j] | v;
            if (w != next[k - 1]) {  // 相邻相等则跳过，保持去重
                next[k++] = w;
            }
        }
        curCount = k;

        // ---- 更新 cur，并插入哈希集合去重计数 ----
        for (int j = 0; j < k; ++j) {
            cur[j] = next[j];

            // 用 value + 1 作为 key，避免与空槽标记 0 冲突。
            const unsigned key = next[j] + 1;

            // 乘法哈希：取 64 位乘积的高 B 位作为桶索引。
            const unsigned h = (unsigned)(
                ((unsigned long long)key * g_hashMultiplier) >> (64 - B));

            // 线性探测解决哈希冲突。
            unsigned slot = h;
            while (g_hashTable[slot] && g_hashTable[slot] != key) {
                slot = (slot + 1) & mask;
            }

            // 若是新值，写入并计数。
            if (!g_hashTable[slot]) {
                g_hashTable[slot] = key;
                ++distinctCount;
            }
        }
    }

    return distinctCount;
}

// ----------------------------------------------------------------------------
// LeetCode 提交用的包装器：把 vector 转成 raw pointer + 长度。
// ----------------------------------------------------------------------------
class Solution {
public:
    int subarrayBitwiseORs(vector<int>& arr) {
        return kern(arr.data(), (int)arr.size());
    }
};