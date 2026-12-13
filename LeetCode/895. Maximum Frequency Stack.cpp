// 想复杂了，还在想最大堆什么，其实就是维护下每个数字的频率，以及在某个频率的时候的入栈顺序就行
// 因为最大频率是单调增长的，移除的时候只有一条路，往回走就行，最佳答案也只是数据结构换了vector，复杂度一致的

class FreqStack {
private:
    unordered_map<int, int> freq;            // val -> 频率
    unordered_map<int, vector<int>> group;   // 频率 -> 该频率下的元素（按入栈顺序）
    int maxFreq = 0;

public:
    FreqStack() {}

    void push(int val) {
        int f = ++freq[val];
        maxFreq = max(maxFreq, f);
        group[f].push_back(val);
    }

    int pop() {
        int val = group[maxFreq].back();
        group[maxFreq].pop_back();
        --freq[val];

        // 如果这个频率空了，最大频率才下降
        if (group[maxFreq].empty()) {
            --maxFreq;
        }
        return val;
    }
};

class FreqStack {
    unordered_map<int,int> freq;
    vector<vector<int>> group;   // group[f] 是频率 f 的元素栈
    int maxF = 0;
public:
    FreqStack() { group.resize(1); }  // 0 号不用

    void push(int val) {
        int f = ++freq[val];
        if (f == (int)group.size()) group.push_back({});
        group[f].push_back(val);
        maxF = max(maxF, f);
    }

    int pop() {
        int ele = group[maxF].back();
        group[maxF].pop_back();
        --freq[ele];
        if (group[maxF].empty()) --maxF;
        return ele;
    }
};