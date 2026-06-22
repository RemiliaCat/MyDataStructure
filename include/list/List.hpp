#pragma once

template <typename T>
class List {
private:
    struct ListNode {
        T data;
        ListNode* next;
        ListNode(const T& val, ListNode* next_ptr = nullptr) : data(val), next(next_ptr) {}
    };

    ListNode* head = nullptr;
    ListNode* tail = nullptr;

public:
    List() : head(nullptr), tail(nullptr) {}
    ~List() { clear(); }

    bool insert(int index, const T& data) {
        if (index < 0) {
            return false;
        }

        // 头插
        if (index == 0) {
            head = new ListNode(data, head);
            if (tail == nullptr) {
                tail = head;
            }
            return true;
        }

        // 寻找index-1
        ListNode* p = head;
        int cur = 0;
        while (p != nullptr and cur < index - 1) {
            p = p->next;
            cur++;
        }

        // index > length or 链表非法
        if (p == nullptr) {
            return false;
        }

        p->next = new ListNode(data, p->next);
        if (p == tail) {
            tail = p->next;
        }
        return true;
    }

    bool erase(int index) {
        // index非法 or 链表非法
        if (index < 0 or head == nullptr) {
            return false;
        }

        // 头删
        if (index == 0) {
            ListNode* q = head;
            head = head->next;
            delete q;
            if (head == nullptr) {
                tail = nullptr;
            }
            return true;
        }

        // 寻找index-1
        ListNode* p = head;
        int cur = 0;
        while (p != nullptr and cur < index - 1) {
            p = p->next;
            cur++;
        }

        // index非法
        if (p == nullptr or p->next == nullptr) {
            return false;
        }

        ListNode* q = p->next;
        if (q == tail) {
            tail = p;
        }
        p->next = q->next;
        delete q;
        return true;
    }

    void clear() {
        ListNode* tmp;
        while (head != nullptr) {
            tmp = head;
            head = head->next;
            delete tmp;
        }
        tmp = head = tail = nullptr;
    }

    bool empty() const { return head == nullptr; }
};
