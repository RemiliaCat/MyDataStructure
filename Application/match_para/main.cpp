#include "stack/LStack.hpp"
#include <cstdio>
#include <string>

using namespace std;

int main() {
    string s = "([]()[[()]()]((())))";
    LStack<char> match;
    int count = 0;
    for (char c : s) {
        switch (c) {
        case '(':
        case '[':
        case '{':
            match.push(c);
            break;
        case ')':
            if (match.empty() or match.peek() != '(') {
                printf("Match failed!");
                return 0;
            }
            match.pop();
            break;
        case ']':
            if (match.empty() or match.peek() != '[') {
                printf("Match failed!");
                return 0;
            }
            match.pop();
            break;
        case '}':
            if (match.empty() or match.peek() != '{') {
                printf("Match failed!");
                return 0;
            }
            match.pop();
            break;
        default:
            break;
        }
    }
    if (not match.empty()) {
        printf("Match failed!");
    }
    return 0;
}
