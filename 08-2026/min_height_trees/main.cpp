#include <vector>
#include <stack>
#include <utility>

using namespace std;

class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        
        vector<vector<int>> adj_list(n);
        for (const vector<int>& edge : edges) {
            adj_list[edge[0]].push_back(edge[1]);
            adj_list[edge[1]].push_back(edge[0]);
        }

        vector<int> min_l(n);
        for (size_t r = 0; r < n; r++) {
            vector<bool> seen(n);
            vector<int> l(n);
            stack<pair<int, int>> s;
            s.push({r, r});
            seen[r] = true;
            l[r] = -1;
            while (!s.empty()) {
                pair<int, int> curr = s.top();
                s.pop();
                l[curr.first] = l[curr.second]++;

                for (int nbr : adj_list[curr]) {
                    if (seen[nbr]) continue;
                    s.push({nbr, curr});
                    seen[nbr] = true;
                }
            }
            int mh = l[0];
            for (int i = 1; i < l.size(); l++) {
                if (l[i] > mh) mh = l[i];
            }
            min_l[r] = mh;
        }
        mh = min_l[0];
        for (int i = 1; i < n; i++) {
            if (l[i] > mh) mh = l[i];
        }
        vector<int> max_roots;
        for (int i = 0; i < n; i++) {
            if (min_l[i] == mh) max_roots.push_back(i);
        }
        return max_roots;
    }
};
