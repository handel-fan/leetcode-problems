// 1. scan the grid to find all rotten fruits, put them into a queue.
        // 2. Initialize an int for time. While the queue is not empty, we
        //    iterate through the entire thing once. initialize a separate queue
        //    for storing upcoming rotten fruits. BFS at each current rot node,
        //    doing only 1 neighbor round discovery, rotting all neighbors (mark
        //    them in the grid). Put those into that temp queue. They will
        //    become the next queue to iterate through for the next temporal
        //    rottening. Increment the int scan again to check for remaining
        //    fresh fruits. If none, return the int. Else return -1
        queue<pair<int,int>> rot_list; for (int row = 0; row < grid.size();
        row++) { for (int col = 0; col < grid[0].size(); col++) { if
        (grid[row][col] == 2) rot_list.emplace_back(row, col); } } int time = 0;
        queue<pair<int, int>> next_rots;
        // Complication here - if everything is rotten, time should not
        // increment
        while (!rot_list.empty()) {

            for (auto [r, c]: get_neighbors(rf.first, rf.second, grid.size(),
              grid[0].size())) { if (grid[r][c] == 1) { grid[r][c] = 2;
              next_rots.emplace_back(r, c); } } if (next_rots.size() == 0)
              break; time++; } for (int row = 0; row < grid.size(); row++) { for
              (int col = 0; col < grid[0].size(); col++) { if (grid[row][col] ==
              1) return -1; } } return time;
