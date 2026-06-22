/*
 * 循环队列
 */

#pragma once

#include <cstddef>
#include <optional>

template <typename T>
class Queue {
private:
    static constexpr std::size_t MaxSize = 100;
    T datas[MaxSize];
    size_t front = 0;
    size_t back = 0;
    size_t size_ = 0;

public:
    Queue() = default;
    bool push(const T &data) {
        // 队列已满
        if (this->full()) {
            return false;
        }
        datas[back] = data;
        // 空间利用效率优化，当back=MaxSize时将其指向首位，即循环队列
        back = (back + 1) % MaxSize;
        size_++;
        return true;
    }
    std::optional<T> pop() {
        if (this->empty()) {
            return std::nullopt;
        }
        T data = datas[front];
        front = (front + 1) % MaxSize;
        size_--;
        return data;
    }
    std::optional<T> peek() const {
        if (this->empty()) {
            return std::nullopt;
        }
        return datas[front];
    }
    bool empty() const { return size_ == 0; }
    bool full() const { return size_ == MaxSize; }
    size_t size() const { return size_; }
};
