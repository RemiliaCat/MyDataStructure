#include <queue>
#include <stack>
#include <vector>

template <class T>
class TreeNode {
private:
    T value;
    bool __root__ = false;
    TreeNode *lchild = nullptr;
    TreeNode *rchild = nullptr;

public:
    TreeNode(const T &val, TreeNode *L = nullptr, TreeNode *R = nullptr) {
        value = val;
        lchild = L;
        rchild = R;
    }
    ~TreeNode() = default;

    auto pre_order() -> std::vector<TreeNode *> {
        std::vector<T> res;
        std::stack<TreeNode *> nodes;
        nodes.push(this);
        while (!nodes.empty()) {
            TreeNode *cur = nodes.top();
            nodes.pop();
            res.push_back(cur);

            if (cur->rchild != nullptr) {
                nodes.push(cur->rchild);
            }
            if (cur->lchild != nullptr) {
                nodes.push(cur->lchild);
            }
        }
        return res;
    }

    auto post_order() -> std::vector<TreeNode *> {
        std::vector<T> res;
        std::stack<TreeNode *> nodes;
        TreeNode *cur = this;
        TreeNode *pre = nullptr;
        while (cur != nullptr || !nodes.empty()) {
            TreeNode *cur = nodes.top();
            while (cur != nullptr) {
                nodes.push(cur);
                cur = cur->lchild;
            }
            cur = nodes.top();
            if (cur->rchild == nullptr || cur->rchild == pre) {
                nodes.pop();
                res.push_back(cur);
                pre = cur;
                cur = nullptr;
            } else {
                cur = cur->rchild;
            }
        }
        return res;
    }

    auto level_order() -> std::vector<TreeNode *> {
        std::vector<TreeNode *> res;
        std::queue<TreeNode *> nodes;
        nodes.push(this);
        while (!nodes.empty()) {
            TreeNode *cur = nodes.front();
            nodes.pop();
            res.push_back(cur);
            if (cur->lchild) {
                nodes.push(cur->lchild);
            }
            if (cur->rchild) {
                nodes.push(cur->rchild);
            }
        }
    }
};

template <class T>
class Tree {};
