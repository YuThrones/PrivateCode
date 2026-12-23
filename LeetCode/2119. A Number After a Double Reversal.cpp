class Solution {
public:
    bool isSameAfterReversals(int num) {
       return num == getRve(getRve(num));
    }

    int getRve(int num) {
        int ans = 0;
        while(num > 0) {
            ans = ans * 10 + num % 10;
            num /= 10;
        }
        return ans;
    }
};