#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <iostream>
#include <cassert>
using std::queue;
using std::unordered_set;
using std::unordered_map;
using std::vector;
using std::cout;

class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};


class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (node == nullptr) {
            return nullptr;
        }

        unordered_set<int> seen;
        queue<Node*> q;
        unordered_map<int, Node*> clone_map;

        q.push(node);
        seen.insert(node->val);
        Node* root_clone_ptr = new Node(node->val);
        clone_map[node->val] = root_clone_ptr;

        while(!q.empty()) {
            Node* curr = q.front();
            q.pop();
            Node* curr_clone_ptr = clone_map[curr->val];

            for (Node* nbr : curr->neighbors) {
                if (seen.contains(nbr->val)) {
                    curr_clone_ptr->neighbors.push_back(clone_map[nbr->val]);
                    continue;
                }
                q.push(nbr);
                seen.insert(nbr->val);
                Node* nbr_clone_ptr = new Node(nbr->val);
                // Insert kvp of nbr value to neighbor clone pointer
                clone_map[nbr->val] = nbr_clone_ptr;

                curr_clone_ptr->neighbors.push_back(nbr_clone_ptr);
            }
        }
        return clone_map[1];
    }
};

int main() {
  // Candidate Test cases:
  // 1. 1 node
  // 2. Prompt
  // 3. singly linked list kind of shape
  // 4. cycle - to test my BFS soln for looping
  // 5. Star graph


  cout << "Starting Case 1\n";
  // Case 1
  Node* root = new Node(1);
  Solution soln;
  Node* clone_root = soln.cloneGraph(root);

  // basic checks of Case 1: whether root and clone_root
  // are the same, whether the values are the same, whether
  // num neighbors are the same (0)


  if (root == clone_root) {
    cout << "root and clone root are the same."
      << "failed case 1.";
  }
  if (clone_root->val != 1) {
    cout << "clone root didn't have correct val.";
  }
  if (clone_root->neighbors.size() != 0) {
    cout << "neighbors not empty, clone root has" << clone_root->neighbors.size() << "neighbors";
  }

  cout << "Starting Case 2\n";
  // Case 2
  Node* two = new Node(2);
  Node* three = new Node(3);
  root->neighbors.push_back(two);
  root->neighbors.push_back(three);
  clone_root = soln.cloneGraph(root);

  if (root == clone_root) {
    cout << "Didn't clone root properly." << "Failed case 2";
    return 1;
  }

  if (clone_root->val != 1) {
    cout << "clone root didn't have correct val.";
    return 1;
  }

  if (clone_root->neighbors.size() != 2) {
    cout << "clone root doesn't have correct number of neighbors.";
    return 1;
  }
  Node* two_clone = nullptr;
  Node* three_clone = nullptr;
  for (Node* n : clone_root->neighbors) {
    if (n->val == 2) {
      two_clone = n;
    }
    else if (n->val == 3) {
      three_clone = n;
    }
  }
  assert(two != two_clone && "two is not different from two clone.");
  assert(three != three_clone && "three is not different from three clone.");



  // Testing this is nontrivial
  // Write what it involves


}
