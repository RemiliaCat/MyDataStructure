#include <iostream>

class Solution {
  public:
    double myPow(double x, int n) {
        if (x == 0) {
            return 0;
        }

        double ans = 1;
        if (n < 0) {
            x = 1 / x;
        }
        unsigned int N = n < 0 ? -(unsigned int)n : n;
        while (N) {
            if (N & 1) {
                ans *= x;
            }
            x *= x;
            N >>= 1;
        }
        return ans;
    }
};

int main() {
    double x;
    int n;

    Solution s;
    std::cin >> x >> n;

    std::cout << s.myPow(x, n);
    return 0;
}
