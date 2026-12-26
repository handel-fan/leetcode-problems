#include <iostream>
using namespace std;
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
  TreeNode *invertTree(TreeNode *root) {
    if (root == nullptr)
      return nullptr;
    TreeNode* clone = new TreeNode(root->val);
    clone->left = invertTree(root->right);
    clone->right = invertTree(root->left);
    return clone;
  }
};

void printTree(TreeNode *root) {
  if (root == nullptr)
    return;
  cout << root->val << endl;

  printTree(root->left);
  printTree(root->right);
}

int main() {
  TreeNode t3(3);
  TreeNode t5(5);
  TreeNode t4(4, &t3, &t5);
  TreeNode t7(7);
  TreeNode t9(9);
  TreeNode t8(8, &t7, &t9);

  TreeNode t6(6, &t4, &t8);

  cout << "before: \n" << endl;
  printTree(&t6);

  Solution soln;

  TreeNode* t6inv = soln.invertTree(&t6);
  cout << "after: \n" << endl;
  printTree(t6inv);
}
