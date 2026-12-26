#include <cassert>
#include <iostream>
#include <stack>
#include <vector>

using namespace std;

class Solution {
public:
  vector<bool> checkIfPrerequisite(int numCourses,
                                   vector<vector<int>> &prerequisites,
                                   vector<vector<int>> &queries) {
    if (prerequisites.size() == 0)
      return vector<bool>(queries.size(), false);
    vector<vector<int>> adj_list(numCourses);
    for (const vector<int> &p : prerequisites) {
      adj_list[p[0]].push_back(p[1]);
    }

    vector<bool> res;
    for (const vector<int> &q : queries) {
      bool query_sat = false;
      stack<int> s;
      vector<bool> seen(numCourses);

      cout << "starting a DFS" << endl;
      s.push(q[0]);
      seen[q[0]] = true;

      while (!s.empty()) {
        int curr = s.top();
        s.pop();

        for (int neighbor : adj_list[curr]) {
          if (seen[neighbor] == true)
            continue;
          if (neighbor == q[1]) {
            query_sat = true;
            break;
          }
          s.push(neighbor);
          seen[neighbor] = true;
        }
        if (query_sat) {
          res.push_back(true);
          break;
        }
      }
      if (!query_sat) {
        res.push_back(false);
      }
    }
    return res;
  }

  // Here, we need to create The equivalent transitive closure graph from the prerequisite graph
  // then go through queries and check whether an edge exists between q_i_start and q_i_end
  vector<bool> checkIfPrerequisiteFaster(int numCourses,
                                   vector<vector<int>> &prerequisites,
                                   vector<vector<int>> &queries) {
    if (prerequisites.size() == 0)
      return vector<bool>(queries.size(), false);
    // We will need a matrix for the fastest reachability lookup here.
    // Pre-initializing the vectors to a certain size ensures that future lookups will work
    vector<vector<bool>> am(numCourses, vector<bool>(numCourses));
    for (const vector<int> &p : prerequisites) {
      am[p[0]][p[1]] = true;
    }

    // Add transitive closure using floyd warshall
    for (int k = 0; k < numCourses; ++k) {
      for (int i = 0; i < numCourses; ++i) {
        for (int j = 0; j < numCourses; ++j) {
          am[i][j] = am[i][j] || (am[i][k] && am[k][j]);
        }
      }
    }

    vector<bool> res(queries.size());
    for (size_t q = 0; q < queries.size(); q++) {
      int q_s = queries[q][0];
      int q_e = queries[q][1];
      res[q] = am[q_s][q_e];
    }
    return res;
  }
};

int main() {
  cout << "test1\n" << endl;
  int numCourses = 5;
  vector<vector<int>> prereqs = {{0, 1}, {1, 3}, {2, 4}, {3, 4}};
  vector<vector<int>> queries = {{0, 4}, {1, 4}, {1, 2}, {4, 3}, {2, 4}};
  Solution soln;
  vector<bool> res = soln.checkIfPrerequisiteFaster(numCourses, prereqs, queries);
  for (bool b : res)
    cout << b << endl;
  assert((res == vector<bool>{true, true, false, false, true}));

  // Test 2
  cout << "test2\n" << endl;

  numCourses = 3;
  prereqs = {};
  queries = {{0,1} ,{0,2}, {1, 2}};
  res = soln.checkIfPrerequisiteFaster(numCourses, prereqs, queries);
  for (bool b : res)
    cout << b << endl;
  assert((res == vector<bool>{false, false, false}));
  
  // Disconnected components - w/queries that explore each component as well as going between them
  cout << "test3\n" << endl;

  numCourses = 5;
  prereqs = {{0,1}, {0,2}, {3, 4}};
  queries = {{0,1} ,{3,4}, {1, 4}};
  res = soln.checkIfPrerequisiteFaster(numCourses, prereqs, queries);
  for (bool b : res)
    cout << b << endl;
  assert((res == vector<bool>{true, true, false}));

  // Backward edge test
  cout << "test4\n" << endl;

  numCourses = 5;
  prereqs = {{0,1}, {0,2}, {3, 4}};
  queries = {{0,1} , {2, 0}};
  res = soln.checkIfPrerequisiteFaster(numCourses, prereqs, queries);
  for (bool b : res)
    cout << b << endl;
  assert((res == vector<bool>{true, false}));
}
