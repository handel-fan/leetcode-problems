#include <iostream>
#include <stack>
#include <unordered_set>
#include <vector>

// 1. Build an adjacency list
// 2. Do DFS on the graph
// 3. If destination wasn't ever seen, return false.
class Solution {
public:
  bool validPath(int n, std::vector<std::vector<int>> &edges, int source,
                 int destination) {
    if (source == destination) {
      return true;
    }
    // Build an adjacency list:

    std::vector<std::unordered_set<int>> adj_list(n);
    // Requires a set to eliminate possible dupes
    for (std::vector<int> edge : edges) {
      adj_list[edge[0]].insert(edge[1]);
      adj_list[edge[1]].insert(edge[0]);
      std::cout << "adding edge between the following: " << edge[0] << "and"
                << edge[1] << std::endl;
    }

    // Use hashsets for seen for O(1) lookup
    std::unordered_set<int> seen{source};
    std::stack<int> st;
    st.push(source);
    int curr;

    while (!st.empty()) {
      int curr = st.top();
      st.pop();
      for (int neighbor : adj_list[curr]) {
        if (neighbor == destination) {
          return true;
        } else if (!seen.contains(neighbor)) {
          seen.insert(neighbor);
          st.push(neighbor);
        }
      }
    }

    return false;
  }
};

int main() {
  // Create a basic case: 0, 1, 2 connected and source and destination are 0 and
  // 2 For the edges, we will need a pointer to a 2D vector



  // std::vector<std::vector<int>> edges_obj{{0, 1}, {1, 2}, {0, 2}};
  //
  // int source = 0, destination = 2;
  //
  // Solution sol{};
  // std::cout << std::boolalpha << sol.validPath(3, edges_obj, source, destination) << std::endl;

  // Try dest island
  std::vector<std::vector<int>> edges_obj{{0, 1}};

  int source = 0, destination = 2;

  Solution sol{};
  std::cout << std::boolalpha << sol.validPath(3, edges_obj, source, destination) << std::endl;


}
