#include <map>
#include <vector>
#include <cassert>
#include <iostream>
using namespace std;
class Solution {
public:
    int numIdenticalPairs(vector<int>& nums) {
        int counter = 0;
        map<int, int> m;
        for (int n: nums) {
            if (m.contains(n)) counter += m[n];
            m[n]++;
            cout << "n: " << n << " " << "counter:" << counter << endl;
        }
        return counter;
    }
};

int main() {
  Solution soln;
  vector<int> v1{1, 3, 2, 3, 4, 4};
  assert(2 == soln.numIdenticalPairs(v1));
  vector<int> v2{1};
  assert(0 == soln.numIdenticalPairs(v2));
  vector<int> v3{1, 1, 3, 3, 3, 4, 4, 4, 4};
  assert(10 == soln.numIdenticalPairs(v3));
  vector<int> v4{1, 2, 3, 4, 5};
  assert(0 == soln.numIdenticalPairs(v4));
  vector<int> v5{2, 2, 2, 2, 2};
  assert(10 == soln.numIdenticalPairs(v5));
}
