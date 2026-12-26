#include <unordered_set>
#include <vector>
#include <cassert>
using namespace std;
class Solution {
public:
  bool hasDuplicateSet(vector<int>& nums) {
    unordered_set<int> s;
    for (int& num : nums) {
      if (s.contains(num)) {
        return true;
      }
      s.insert(num);
    }
    return false;
  }

  bool hasDuplicate(vector<int>& nums) {

    return false;
  }
};

int main() {
  Solution soln;
  vector<int> v1{0, 1, 2, 3, 5};
  assert(soln.hasDuplicate(v1) == false);

  vector<int> v2{1, 1, 2, 3, 5};
  assert(soln.hasDuplicate(v2) == true);
}
