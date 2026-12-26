#include <iostream>
#include <stack>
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
  void inorderTraversal(TreeNode *root) {
    if (root == nullptr)
      return;

    TreeNode *curr = root;
    stack<TreeNode *> s;
    while (curr != nullptr || !s.empty()) {
      while (curr != nullptr) {
        s.push(curr);
        curr = curr->left;
      }
      curr = s.top();
      s.pop();
      cout << curr->val << endl;

      curr = curr->right;
    }
  }

  void short_preorderTraversal(TreeNode *root) {
    if (root == nullptr)
      return;
    stack<TreeNode *> s;

    s.push(root);
    while (!s.empty()) {
      curr = s.top();
      s.pop();
      cout << curr->val << endl;

      if (curr->right)
        s.push(curr->right);
      if (curr->left)
        s.push(curr->left);
    }
  }
  void pre_iterative(TreeNode *root) {
    if (root == nullptr)
      return;

    TreeNode *curr = root;
    stack<TreeNode *> s;
    while (!s.empty() || curr != nullptr) {
      while (curr != nullptr) {
        cout << curr->val << endl;
        s.push(curr);
        curr = curr->left;
      }
      curr = s.top();
      s.pop();
      curr = curr->right();
    }
  }

  void postorderTraversal(TreeNode *root) {
    if (root == nullptr)
      return;

    inorderTraversal(root->left);
    inorderTraversal(root->right);
    cout << root->val << endl;
  }

  void post_iterative(TreeNode *root) {
    if (root == nullptr)
      return;

    stack<TreeNode *> s1;
    stack<TreeNode *> s2;

    s1.push(root);
    TreeNode *curr = root;
    while (!s.empty() || curr != nullptr) {
      while (curr != nullptr) {
        s.push(curr);
        curr = curr->left;
      }
      curr = s.top();
      s.pop();

      if (curr->right == nullptr)
        cout << curr << endl;
    }
  }
};

int main() {
  TreeNode t0(0);
  TreeNode t2(2);
  TreeNode t1(1, &t0, &t2);

  Solution soln;
  soln.inorderTraversal(&t1);
}
