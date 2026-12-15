// 原始解法不行，超时了
// 其实可以观察得出循环周期，不过更通用的办法还是记录重复出现的时间
// 在代码中确定周期，这样不仅是8位可以用

class Solution {
public:
    vector<int> prisonAfterNDays(vector<int>& cells, int n) {
        int num = cells.size();
        vector<int> temp(num, 0);
        for(int i = 0; i < n; ++i) {
            for(int j = 0; j < num; ++j) {
                if (j == 0 || j == num - 1) {
                    temp[j] = 0;
                }
                else {
                    temp[j] = cells[j - 1] == cells[j + 1];
                }
                cells = temp;
            }
        }
        return cells;
    }
};


class Solution {
public:
    vector<int> prisonAfterNDays(vector<int>& cells, int n) {
        unordered_map<int, int> seen;

        while (n > 0) {
            int key = 0;
            for (int i = 0; i < 8; ++i) key = (key << 1) | cells[i];

            if (seen.count(key)) {
                n %= (seen[key] - n);
                if (n == 0) break;   // 关键修复：剩余 0 天直接结束
            }
            seen[key] = n;

            vector<int> next(8, 0);
            for (int i = 1; i < 7; ++i)
                next[i] = (cells[i - 1] == cells[i + 1]);
            cells = next;
            --n;
        }
        return cells;
    }
};