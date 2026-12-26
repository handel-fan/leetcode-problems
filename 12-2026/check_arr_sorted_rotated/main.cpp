#include <cassert>
#include <iostream>
#include <vector>
using namespace std;
class Solution {
public:
  bool check(vector<int> &nums) {
    if (nums.size() == 1) return true;
    if (nums.size() == 2) return true;
    for (int i = 0; i < nums.size(); i++) {
      if (nums[i] > nums[i + 1]) {
        cout << "nums[nums.size() - 1]: " 
             << nums[nums.size() - 1] << "\n"
             << "nums[0]: " << nums[0] << endl;
        if (nums[nums.size() - 1] > nums[0]) return false;
        i++;
        for (;i < nums.size() - 1; i++) {
          if (nums[i] > nums[i + 1]) {
            cout << "i: " << i << "\n" 
                 << "nums[i]: " << nums[i] << "\n" 
                 << "nums[i + 1]: " 
                 << nums[i + 1] << endl;
            return false;
          }
        }
        return true;
      }
    }
    return true;
  }

  bool naive_check_2(vector<int> &nums) {
    for (int offset = 0; offset < nums.size(); offset++) {
      bool invalid = false;
      for (int i = 0; i < nums.size() - 1; i++) {
        if (offset == 2 && i == 3) {
          cout << "First num: " << nums[(i + offset) % nums.size()] << " "
               << "Second num: " << nums[(i + offset + 1) % nums.size()]
               << endl;
        }
        if (nums[(i + offset) % nums.size()] >
            nums[(i + offset + 1) % nums.size()]) {
          invalid = true;
          break;
        }
      }
      if (invalid)
        continue;
      cout << "Offset: " << offset << endl;
      return true;
    }
    return false;
  }
};

int main() {
  Solution s;
  vector<int> v6{5, 3, 1, 4, 5};
  assert(false == s.check(v6));

  cout << "\nv1: " << endl;
  vector<int> v1{5, 1, 2, 3, 4};
  assert(true == s.check(v1));
  vector<int> v2{1, 2, 3, 4, 5};
  assert(true == s.check(v2));
  vector<int> v3{2, 3, 4, 5, 1};
  assert(true == s.check(v3));
  vector<int> v4{1, 3, 4, 7, 9, 11};
  assert(true == s.check(v4));
  vector<int> v5{5, 8, 1, 3, 4};
  assert(true == s.check(v5));
  vector<int> v7{1};
  assert(true == s.check(v7));
  vector<int> v8{4, 3, 2, 1};
  assert(false == s.check(v8));
  cout << "All tests passed" << endl;
}
