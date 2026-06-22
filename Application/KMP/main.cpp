#include <iostream>
#include <string>
#include <vector>

auto build_next(const std::string &patt) -> std::vector<int> {
    // 采用递推方式构建的next数组
    // next[i]的定义：patt[0...i]的最长共同前后缀的长度
    size_t patt_len = patt.size();
    size_t cur_prefix_len = 0;
    size_t i = 1;
    std::vector<int> res{0};
    // 假设已知当前next的共同前后缀
    while (i < patt_len) {
        // case 1: patt后缀串的下一个字符与patt前缀串的第cur_prefix_len+1个字符匹配
        if (patt[i] == patt[cur_prefix_len]) {
            cur_prefix_len++, i++;
            res.push_back(cur_prefix_len);
        } else { // case 2: 不匹配，那么尽可能在前缀中寻找相同的后缀
            if (cur_prefix_len == 0) {
                res.push_back(0);
                i++;
            } else {
                // 因为最长的共同前后缀一定是相同的，故只需从前缀中找到当前前后缀字串的最长前后缀
                // 即假设模式串为ABAB C ABAB B (0012 0 1234 ?), 那么ABAB无法与B构成更长的前后缀
                // 但左边的ABAB作为一个前后缀，其自身的最长前后缀已经被我们计算了，就是next[3]
                // 而刚好，我们知道当前patt最长前后缀的长度cur_prefix_len就是ABAB的长度4，4-1即next[3]
                cur_prefix_len = res[cur_prefix_len - 1];
            }
        }
    }
    return res;
}

auto kmp_search(const std::string &text, const std::string &patt) -> size_t {
    if (patt.empty()) {
        return 0;
    }

    auto next = build_next(patt);
    size_t text_cur = 0;
    size_t patt_cur = 0;
    size_t main_len = text.size();
    size_t patt_len = patt.size();
    while (text_cur < main_len) {
        if (text[text_cur] == patt[patt_cur]) { // 若匹配，则双双指向下一位
            text_cur++;
            patt_cur++;
        } else if (patt_cur > 0) { // 若不匹配，则寻找pattern中要跳过的长度
            patt_cur = next[patt_cur - 1];
        } else { // 再者，说明第一个字符就失配了
            text_cur++;
        }

        if (patt_cur == patt_len) {
            return text_cur - patt_len; // 返回起始位置
        }
    }
    return std::string::npos;
}

auto main() -> int {
    std::string patt_str = "ABABC";
    std::string text_str;

    std::cout << "The text needed:";
    std::cin >> text_str;

    size_t offset = kmp_search(text_str, patt_str);
    std::cout << "The pattern's locate at " << offset << std::endl;
    return 0;
}
