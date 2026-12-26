#include <algorithm>
#include <cassert>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (root == nullptr) return 0;
        return std::max(1 + maxDepth(root->left), 1 + maxDepth(root->right));
    }
};

int main() {
  Solution soln;
  TreeNode n1(1);
  TreeNode n3(3);
  TreeNode n5(5);
  TreeNode n7(7);
  TreeNode n8(8);
  TreeNode n9(9);

  TreeNode n2(2, &n1, &n3);
  TreeNode n6(6, &n5, &n7);
  TreeNode n4(4, &n2, &n6);

  int md = 3;
  assert(soln.maxDepth(&n4) == md);
}
