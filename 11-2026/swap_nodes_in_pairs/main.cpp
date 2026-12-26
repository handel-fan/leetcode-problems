struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
  ListNode *swapPairs(ListNode *head) {
    if (head == nullptr)
      return nullptr;
    if (head->next == nullptr)
      return head;
    ListNode *t1 = head;
    ListNode *t2 = head->next;
    ListNode *t3 = head->next->next;
    t2->next = t1;
    t1->next = t3;
    ListNode *first = t2;
    head = t3;
    ListNode *prev = t1;
    while (head != nullptr && head->next != nullptr) {
      ListNode *tt3 = head->next->next;
      ListNode *tt2 = head->next;
      tt2->next = head;
      head->next = tt3;
      prev->next = tt2;
      prev = head;
      head = tt3;
    }
    return first;
  }
};
// 2->1->4->3
int main() {
  Solution soln;
  ListNode s3(3);
  ListNode s4(4, &s3);
  ListNode s1(1, &s4);
  ListNode s2(2, &s1);

  soln.swapPairs(&s2);
}
