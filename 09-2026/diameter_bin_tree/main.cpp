#include <algorithm>
#include <iostream>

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
  int diameterOfBinaryTree(TreeNode* root) {
    int diameter = 0;
    height(root, diameter);
    return diameter;
  }

private:
  int height(TreeNode* root, int& diameter) {
    if (root == nullptr) return 0;

    int lh = height(root->left, diameter);
    int rh = height(root->right, diameter);

    diameter = max(diameter, lh + rh);

    return 1 + max(lh, rh);
  }
};

int main() {
  TreeNode n30(30);
  TreeNode n20(20);
  TreeNode n50(50);
  TreeNode n10(10);
  TreeNode n25(25);
  TreeNode n70(70);
  TreeNode n90(90);

  n30.left = &n20;
  n30.right = &n50;

  n20.left = &n10;
  n20.right = &n25;

  n50.right = &n70;
  n70.right = &n90;

  Solution soln;
  int ans = soln.diameterOfBinaryTree(&n30);

  cout << "diameter: " << ans << endl;

  return 0;
}
