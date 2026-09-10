#include <unordered_map>
#include <vector>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
  public:
    vector<int> nodesBetweenCriticalPoints(ListNode *head) {
        if (head == nullptr) {
            return {-1, -1};
        }
        int minD = -1, maxD = -1;
        int first = -1, last = -1;
        int offset = 0;
        for (auto *p1 = head; p1 != nullptr; p1 = p1->next) {
            auto p2 = p1->next;
            if (p2 == nullptr) {
                break;
            }
            auto p3 = p2->next;
            if (p3 == nullptr) {
                break;
            }
            if (p2->val > max(p1->val, p3->val) ||
                p2->val < min(p1->val, p3->val)) {
                if (last != -1) {
                    minD =
                        (minD == -1 ? offset - last : min(minD, offset - last));
                    maxD = max(maxD, offset - first);
                }
                if (first == -1) {
                    first = offset;
                }
                last = offset;
            }
            ++offset;
        }
        return {minD, maxD};
    }
};
