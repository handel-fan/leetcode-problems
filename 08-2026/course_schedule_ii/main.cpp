#include <cassert>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Solution {
public:
  vector<int> findOrder(int numCourses, vector<vector<int>> &prerequisites) {

    vector<int> indegrees(numCourses);
    vector<vector<int>> adj_list(numCourses);
    for (const vector<int> &p : prerequisites) {
      cout << "Processing prerequisite: [" << p[0] << ", " << p[1] << "]"
           << endl;
      indegrees[p[0]]++;
      adj_list[p[1]].push_back(p[0]);
    }
    queue<int> q;
    for (size_t i = 0; i < indegrees.size(); i++) {
      cout << "i: " << i << endl;
      if (indegrees[i] == 0) {
        cout << "checked indegrees[" << i << "] it was 0" << endl;
        q.push(i);
      }
    }

    vector<int> o;
    while (!q.empty()) {
      int curr = q.front();
      q.pop();

      o.push_back(curr);

      for (int nbr : adj_list[curr]) {
        indegrees[nbr]--;
        if (indegrees[nbr] == 0) {
          q.push(nbr);
        }
      }
    }
    if (o.size() != numCourses) {
      cout << "I'm returning empty because o.size is not " << numCourses
           << " it is " << o.size() << endl;
      return vector<int>();
    } else {
      return o;
    }
  }
};

int main() {
  Solution soln;
  // Test 1: classic topological ordering case
  int numCourses = 4;
  vector<vector<int>> prereqs{{1, 0}, {2, 0}, {3, 2}};
  vector<int> expected{0, 1, 2, 3};
  auto actual = soln.findOrder(numCourses, prereqs);
  cout << "actual:" << endl;
  for (int a : actual)
    cout << a << endl;

  assert(expected == actual);

  cout << "\nTest 2" << endl;
  // Test 2: cycle (empty list return)
  numCourses = 4;
  prereqs = {{1, 0}, {2, 1}, {3, 2}, {1, 3}};
  expected = {};
  actual = soln.findOrder(numCourses, prereqs);
  cout << "actual:" << endl;
  for (int a : actual)
    cout << a << endl;
  assert(expected == actual);

  cout << "\nTest 3" << endl;
  // Test 3: no edges
  numCourses = 4;
  prereqs = {};
  // Will work because of for loop order of indegrees
  expected = {0, 1, 2, 3};
  actual = soln.findOrder(numCourses, prereqs);

  assert(expected == actual);

  // Test 4: Disconnected Components
  numCourses = 5;
  prereqs = {{1, 0}, {2, 1}, {4, 3}};
  expected = {0, 1, 2, 3, 4};
  ;
  actual = soln.findOrder(numCourses, prereqs);

  assert(expected == actual);

  // Test 5: No prereqs constraints testing
  numCourses = 1;
  prereqs = {};
  expected = {1};
  actual = soln.findOrder(numCourses, prereqs);

  assert(expected == actual);

  // Given this problem, here's another test I could do:
  // Branching with multiple indegrees at the end
  // Ex: 0 - 1 -2
  //     |     /
  //     3 - 4
  // What that contests for is that two must absolutely be at the very end
}
