#include <cassert>

struct TreeNode {
  int val;
  TreeNode *left;
  TreeNode *right;
  TreeNode() : val(0), left(nullptr), right(nullptr) {}
  TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
  TreeNode(int x, TreeNode *left, TreeNode *right)
      : val(x), left(left), right(right) {}
};

class Solution {
public:
  bool isSameTree(TreeNode *p, TreeNode *q) {
    if (p == nullptr)
      return q == nullptr;
    if (q == nullptr)
      return false;
    if (p->val != q->val)
      return false;
    return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
  }
};

int main() {
  Solution soln;
  TreeNode n1(1);
  TreeNode n3(3);
  TreeNode n2(2, &n1, &n3);

  TreeNode n1a(1);
  TreeNode n3a(3);
  TreeNode n2a(2, &n1a, &n3a);

  assert(soln.isSameTree(&n2, &n2a));
}
