#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    int maxNumberOfFamilies(int n, vector<vector<int>> &reservedSeats) {
        int L = 0b11110000;
        int M = 0b11000011;
        int R = 0b00001111;

        unordered_map<int, int> occupied;
        for (const auto &seat : reservedSeats) {
            if (seat[1] >= 2 && seat[1] <= 9) {
                occupied[seat[0]] |= (1 << (seat[1] - 2));
            }
        }

        int ans = 2 * (n - occupied.size());
        for (const auto &[row, bits] : occupied) {
            if ((bits | L) == L || (bits | M) == M || (bits | R) == R) {
                ++ans;
            }
        }
        return ans;
    }
};
