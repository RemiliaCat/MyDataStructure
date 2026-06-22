/*
 * 链式队列
 */

#pragma once

#include <optional>

template <typename T>
class LQueue {
private:
    struct Node {
        T data;
        Node *next = nullptr;
        Node(const T &val, Node *next_ptr = nullptr) : data(val), next(next_ptr) {}
    };
    Node *front = nullptr;
    Node *back = nullptr;
    size_t size_ = 0;

public:
    LQueue() = default;
    LQueue(const LQueue &) = delete;
    LQueue &operator=(const LQueue &) = delete;
    ~LQueue() { this->clear(); }
    void push(const T &data) {
        auto *node = new Node(data);
        if (this->empty()) {
            front = node;
            back = node;
        } else {
            back->next = node;
            back = node;
        }
        size_++;
    }
    std::optional<T> pop() {
        if (this->empty()) {
            return std::nullopt;
        }
        Node *tmp = front;
        T value = front->data;
        front = front->next;
        if (front == nullptr) {
            back = nullptr;
        }
        delete tmp;
        size_--;
        return value;
    }
    std::optional<T> peek() const {
        if (this->empty()) {
            return std::nullopt;
        }
        return front->data;
    }
    void clear() {
        while (front != nullptr) {
            Node *tmp = front;
            front = front->next;
            delete tmp;
        }
        back = nullptr;
        size_ = 0;
    }
    bool full() const = delete;
    bool empty() const { return size_ == 0; }
    size_t size() const { return size_; }
};
