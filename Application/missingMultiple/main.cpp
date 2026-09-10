#include <unordered_set>
#include <vector>


using namespace std;

class Solution {
public:
    int missingMultiple(vector<int> &nums, int k) {
        unordered_set<int> uniqued(nums.begin(), nums.end());
        int ans = k;
        while (uniqued.count(ans)) {
            ans += k;
        }
        return ans;
    }
};
