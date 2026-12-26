#include <vector>
#include <queue>
#include <cassert>
#include <iostream>
using namespace std;

class Solution {
public:
  int orangesRotting(vector<vector<int>>& grid) {
    // Overall Strategy is to do layered BFS on every connected component at the same time to see how much time it takes.
    // 1. We have to find every rotting fruit. You cannot start layered BFS on every connected component if you can't even find the rotting fruit.
    // 2. You enqueue fresh fruit adjacent to rotten fruit at t=t' With those fruits having t=t'+1. Time is never used to make a decision.
    // 3. There are some bookkeeping pitfalls with how you are going to handle the very last node scene. You will probably have to constantly 
    //    Maintain the last time you saw.
    queue<pair<pair<int, int>, int>> q;
    for (size_t row = 0; row < grid.size(); row++) {
      for (size_t col = 0; col < grid[0].size(); col++) {
        if (grid[row][col] == 2) q.push({{row, col}, 0});
      }
    }
    int t = 0;
    while (!q.empty()) {
      pair<pair<int, int>, int> curr = q.front();
      q.pop();
      for (const auto [r, c] : get_neighbors(curr.first.first, curr.first.second, grid.size(), grid[0].size())) {
        if (grid[r][c] == 1) {
          q.push({{r, c}, curr.second + 1});
          grid[r][c] = 2;
          if (curr.second + 1 > t) {
            t = curr.second + 1;
            cout << "updated t to: " << t << endl;
          }

        }
      }
    }
    for (size_t row = 0; row < grid.size(); row++) {
      for (size_t col = 0; col < grid[0].size(); col++) {
        if (grid[row][col] == 1) return -1;
      }
    }
    return t;
  }

  vector<pair<int, int>> get_neighbors(int row, int col, size_t num_rows, size_t num_cols) {
    vector<pair<int, int>> n;
    if (row > 0) {
      n.emplace_back(row - 1, col);
    }
    if (row < num_rows - 1) {
      n.emplace_back(row + 1, col);
    }
    if (col > 0) {
      n.emplace_back(row, col - 1);
    }
    if (col < num_cols - 1) {
      n.emplace_back(row, col + 1);
    }
    return n;
  }
};

int main() {
  Solution soln;
  vector<vector<int>> grid1{{1}};
  int ans = soln.orangesRotting(grid1);
  cout << "ans: " << ans << endl;
  assert(ans == -1);

  vector<vector<int>> grid2{{}};
  ans = soln.orangesRotting(grid2);
  cout << "ans: " << ans << endl;
  assert(ans == 0);

  vector<vector<int>> grid3{{1, 0, 0}, {2, 0, 0}, {0, 0, 0}};
  ans = soln.orangesRotting(grid3);
  cout << "ans: " << ans << endl;
  assert(ans == 1);

  vector<vector<int>> grid4{{1, 1, 1}, {1, 2, 1}, {1, 1, 1}};
  ans = soln.orangesRotting(grid4);
  cout << "ans: " << ans << endl;
  assert(ans == 2);

  vector<vector<int>> grid5{{1, 1, 1}, {1, 1, 1}, {1, 1, 1}};
  ans = soln.orangesRotting(grid5);
  cout << "ans: " << ans << endl;
  assert(ans == -1);

  vector<vector<int>> grid6{{2, 2, 2}, {2, 2, 2}, {2, 2, 2}};
  ans = soln.orangesRotting(grid6);
  cout << "ans: " << ans << endl;
  assert(ans == 0);

  vector<vector<int>> grid7{{1, 2, 1}, {0, 0, 0}, {1, 2, 1}};
  ans = soln.orangesRotting(grid7);
  cout << "ans: " << ans << endl;
  assert(ans == 1);

}
