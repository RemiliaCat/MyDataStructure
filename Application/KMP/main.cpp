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
            // case 2.1: 一开始即失配
            if (cur_prefix_len == 0) {
                res.push_back(0);
                i++;
            } else {
                /*
                 * case 2.2:
                 *
                 * 假设模式串为ABACABAB，已经计算完了除最后一字符的所有Next: 0010123?
                 * 那么?（即B的Next）的计算过程如下：
                 * 此时cur_prefix_len=3, patt_index=6
                 * case1条件不通过，于是进入case2.2
                 * 即寻找带上当前字符B的次最长前后缀
                 * 我们可以关注一下ABAC和ABAB，其中的C和B都是要被比较的字符，而ABA都是重复的
                 * 既然ABA是重复的，那么代表了左边的ABA与右边的ABA等价，也就是他们（ABA）的最长前后缀都是A，长度都是1
                 * 而我们刚刚得知ABA=ABA，却无法扩展成ABAC=ABAB，那就只能把目光朝着更小的范围上去考虑了
                 *
                 * 于是考虑一个问题：
                 * 更小的范围，范围到底在哪里？
                 * 答：由于已知了目前能找到的最长前后缀maxK，故更小的答案一定在begin...maxK-1之间，（或者end-maxK...end）
                 * 比如ABA=ABA是最长的，那么稍微没那么长的便是A=A
                 * 也就是说我们需要在ABA这个最长前后缀子串中寻找次长前后缀
                 * 而这一步的实现，便是依靠“逻辑上”将B移至C的位置，让ABA与B进行逻辑检测，看看有没有次长子串能产生
                 *
                 * 这一步该如何实现呢，我们该怎么精准定位B对应的那个C的位置信息呢
                 * 这里又要用到ABA等价特性，右边的ABA的Next刚好存储了最长前后缀ABA的长度信息
                 * 而长度，当然可以转化为位置信息，ABA长3，3-1=2，刚好是左边ABA的右A下标
                 * 做完这一步，我们就开始模拟所谓的“将C换成B”，即case2.2的cur_prefix_len=next[2]=1
                 * 以此进入case1，确信patt[cur_prefix_len] == patt[patt_index(B的下标)]是否成立
                 * 很明显，前缀是AB，后缀是AB，成立，于是++cur_prefix_len
                 *
                 * 实际上，就是允许cur_prefix_len回溯，但绝对不允许patt_index回溯，然后next[next[next[...]-1]-1]无限找次长子串递归罢了
                 */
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
