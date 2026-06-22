#pragma once

template <typename T>
class SList {
private:
    struct Node {
        T data;
        int next = -1;
        Node(const T &val, int next_index = -1) : data(val), next(next_index) {}
    };
    int head = 0;
};
