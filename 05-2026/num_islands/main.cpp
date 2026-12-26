#include <queue>
#include <utility>
#include <vector>
#include <iostream>

using std::pair;
using std::queue;
using std::vector;
using std::cout;
using std::endl;

class Solution {
public:
  int numIslands(vector<vector<char>> &grid) {
    int total_rows = grid.size(), total_columns = grid[0].size();
    int island_count = 0;
    vector<vector<bool>> seen(total_rows, 
                              vector<bool>(total_columns, false));
    for (int r = 0; r < total_rows; r++) {
      for (int c = 0; c < total_columns; c++) {
        if (grid[r][c] == '0' || seen[r][c]) {
          continue;
        }

        // By this point, we know we are looking at a
        // land mass we haven't seen yet. We need to BFS
        // and find every land cell in this island.
        island_count++;
        queue<pair<int, int>> q{};

        q.push({r, c});
        seen[r][c] = true;
        while (!q.empty()) {
          auto [bfs_r, bfs_c] = q.front();
          q.pop();

          vector<pair<int, int>> neighbors =
            get_neighbors(bfs_r, bfs_c, total_rows, total_columns);
          for (auto [neighbor_r, neighbor_c] : neighbors) {
            if (grid[neighbor_r][neighbor_c] == '1' && !seen[neighbor_r][neighbor_c]) {
              q.push({neighbor_r, neighbor_c});
              seen[neighbor_r][neighbor_c] = true;
            }
          }
        }
      }
    }
    return island_count;
  }

  vector<pair<int, int>> get_neighbors(int row, int column, int total_rows,
                                       int total_columns) {
    // Plan is to assess all 4 normal neighbors and reject the ones
    // which are negative or out of bounds.
    vector<pair<int, int>> neighbors{};
    if (row > 0) {
      neighbors.push_back({row - 1, column});
    }
    if (row < total_rows - 1) {
      neighbors.push_back({row + 1, column});
    }
    if (column > 0) {
      neighbors.push_back({row, column - 1});
    }
    if (column < total_columns - 1) {
      neighbors.push_back({row, column + 1});
    }
    return neighbors;
  }
};

void test(vector<vector<char>> grid, int correct_answer) {
  cout << "\n[TEST_START] Running test:\n" << endl;
  Solution sol{};
  int answer = sol.numIslands(grid);
  if (answer == correct_answer) {
    cout << "[TEST_END] Answer was correct" << endl;
  }
  else {
    cout << "[TEST_END] Expected: " << correct_answer << " got: " << answer << endl;
  }
}

int main() {
  // Smallest possible input:
  vector<vector<char>> grid_min1 = {{'0'}};
  test(grid_min1, 0);
  vector<vector<char>> grid_min2 = {{'1'}};
  test(grid_min2, 1);
  vector<vector<char>> grid3x3neg(3, vector<char>(3, '0'));
  test(grid3x3neg, 0);
  vector<vector<char>> grid3x3pos(3, vector<char>(3, '1'));
  test(grid3x3pos, 1);
  vector<vector<char>> last_elem(5, vector<char>(5, '0'));
  last_elem[4][4] = '1';
  test(last_elem, 1);
  vector<vector<char>> corners_and_edges = {
    {'1', '1', '1'},
    {'1', '0', '1'},
    {'1', '1', '1'},
  };
  test(corners_and_edges, 1);
  vector<vector<char>> one_row = {
    {'1','0','0'},
    {'1','0','0'},
    {'1','0','0'},
  };
  test(one_row, 1);

  vector<vector<char>> one_column = {
    {'1','1','1'}     ,
    {'0','0','0'}     ,
    {'0','0','0'}     ,
  };
  test(one_column, 1);

}

