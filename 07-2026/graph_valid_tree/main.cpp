#include <vector>
#include <stack>
#include <cassert>

using namespace std;

class Solution {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        if (edges.size() != n - 1) return false;
        // We've established 1/2 of what is necessary to conclude
        // the graph is a tree

        vector<vector<int>> adj_list(n);
        for (const vector<int>& edge : edges) {
            adj_list[edge[0]].push_back(edge[1]);
            adj_list[edge[1]].push_back(edge[0]);
        }

        stack<int> s; 
        vector<int> seen(n);

        s.push(0);
        seen[0] = true;
        int visited_nodes = 0;

        while (!s.empty()) {
            int curr = s.top();
            s.pop();

            for (int neighbor : adj_list[curr]) {
                if (seen[neighbor]) continue;
                s.push(neighbor);
                seen[neighbor] = true;
                visited_nodes++;
            }
        }
        
        return visited_nodes == n - 1;
    }
};

int main() {
  int n = 1;
  vector<vector<int>> edges;
  Solution soln;
  bool res = soln.validTree(n, edges);
  assert(res);

  // test cases: 1 average tree, 1 with a cycle, 1 with disconnected component

  // avg case:

  n = 5;
  edges = {{0, 1}, {0, 2}, {2, 3}, {2, 4}};
  res = soln.validTree(n, edges);
  assert(res);

  // cycle:
  n = 3;
  edges = {{0, 1}, {0, 2}, {1, 2}};
  res = soln.validTree(n, edges);
  assert(!res);

  // disconnected component: (trivial since n-1)
  n = 4;
  edges = {{0, 1}, {0, 2}};
  res = soln.validTree(n, edges);
  assert(!res);

  // disconnected component with cycle and n-1 edges
  n = 4;
  edges = {{0, 1}, {0, 2}, {2, 1}};
  res = soln.validTree(n, edges);
  assert(!res);


}
