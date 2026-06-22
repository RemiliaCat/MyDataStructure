/*
 * 普通四则运算
 * 我们假设所有操作数都是个位，假设一切数学操作合法，假设表达式正确无误
 */

#include "stack/LStack.hpp"
#include <iostream>
#include <string>


using namespace std;

int prior(char op) {
    switch (op) {
    case '+':
    case '-':
        return 0;
    case '*':
    case '/':
        return 1;
    default:
        return -1;
    }
}

string mid_to_post(const string &raw) {
    LStack<char> op;
    string res = "";
    for (char c : raw) {
        if (isdigit(c)) {
            res.push_back(c);
        } else if (c == '(') {
            op.push(c);
        } else if (c == ')') {
            while (op.peek() != '(') {
                res.push_back((op.pop()));
            }
            op.pop();
        } else if (c == '+' or c == '-' or c == '*' or c == '/') {
            while (not op.empty()) {
                char top = op.peek();
                if (top == '(' or prior(top) < prior(c)) {
                    break;
                }
                res.push_back(op.pop());
            }
            op.push(c);
        }
    }
    while (not op.empty()) {
        res.push_back(op.pop());
    }
    return res;
}

int calc_post(const string &post_expr) {
    LStack<int> num;
    for (char c : post_expr) {
        if (isdigit(c)) {
            num.push(c - '0');
        } else if (c == '+') {
            num.push(num.pop() + num.pop());
        } else if (c == '-') {
            num.push(-(num.pop() - num.pop()));
        } else if (c == '*') {
            num.push(num.pop() * num.pop());
        } else if (c == '/') {
            int tmp = num.pop();
            num.push(num.pop() / tmp);
        }
    }
    return num.pop();
}

int main() {
    string mid_expr = "1+2-3*4/6+7";
    string post_expr = mid_to_post(mid_expr);
    cout << "post_expr: " << post_expr << endl;
    cout << "calc anwser: " << calc_post(post_expr) << endl;
    return 0;
}
