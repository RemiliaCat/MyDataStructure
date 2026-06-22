#pragma once

template <typename T>
class LStack {
private:
    struct Node {
        T data;
        Node *next = nullptr;
        Node(const T &val, Node *next_ptr = nullptr) : data(val), next(next_ptr) {}
    };
    Node *top = nullptr;

public:
    LStack() = default;
    ~LStack() { this->clear(); }
    void push(const T &val) { top = new Node(val, top); }
    T pop() {
        Node *tmp = top;
        T value = tmp->data;
        top = top->next;
        delete tmp;
        return value;
    }
    T peek() const { return top->data; }
    bool empty() const { return top == nullptr; }
    void clear() {
        while (top != nullptr) {
            Node *tmp = top;
            top = top->next;
            delete tmp;
        }
    }
};
