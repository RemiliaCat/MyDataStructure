#include <string>
#include <vector>

using namespace std;

class Solution {
  public:
    string longestCommonPrefix(vector<string> &strs) {
        if (strs.empty()) {
            return "";
        }
        string ans = strs[0];
        size_t prefixLen = ans.size();
        for (size_t i = 1; i < strs.size(); ++i) {
            size_t j = 0;
            while (j < prefixLen && j < strs[i].size() &&
                   ans[j] == strs[i][j]) {
                ++j;
            }
            prefixLen = j;
        }
        return ans.substr(0, prefixLen);
    }
};
