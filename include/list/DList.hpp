#pragma once

template <typename T>
class DList {
private:
    struct DListNode {
        T data;
        DListNode* next = nullptr;
        DListNode* prev = nullptr;
        DListNode(const T& val, DListNode* next_ptr = nullptr, DListNode* prev_ptr = nullptr)
            : data(val), next(next_ptr), prev(prev_ptr) {}
    };

    DListNode* head = nullptr;

public:
    DList() { head = nullptr; }

    ~DList() { clear(); }

    bool empty() const { return head == nullptr; }

    void push_back(const T& val) {
        auto* node = new DListNode(val);
        if (head == nullptr) {
            head = node;
            return;
        }
        DListNode* p = head;
        while (p->next != nullptr) {
            p = p->next;
        }
        p->next = node;
        node->prev = p;
    }

    void push_front(const T& val) {
        auto* node = new DListNode(val);
        node->next = head;
        if (head != nullptr) {
            head->prev = node;
        }
        head = node;
    }

    bool insert_after(const T& val, DListNode* pos) {
        if (pos == nullptr) {
            return false;
        }
        auto* node = new DListNode(val);
        node->next = pos->next;
        node->prev = pos;
        if (pos->next != nullptr) {
            pos->next->prev = node;
        }
        pos->next = node;
        return true;
    }

    bool erase_after(DListNode* pos) {
        if (pos == nullptr) {
            return false;
        }
        DListNode* nxt = pos->next;
        if (nxt == nullptr) {
            return false;
        }
        pos->next = nxt->next;
        if (nxt->next != nullptr) {
            nxt->next->prev = pos;
        }
        delete nxt;
        return true;
    }

    void clear() {
        while (head != nullptr) {
            auto* tmp = head;
            head = head->next;
            delete tmp;
        }
    }
};
