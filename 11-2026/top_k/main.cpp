#include <unordered_map>
#include <vector>
#include <algorithm>
#include <functional>
#include <cassert>
#include <iostream>
using namespace std;

class Solution {
public:
  vector<int> topKFrequent(vector<int>& nums, int k) {
    if (nums.size() == 1) {
      return {nums[0]};
    }
    unordered_map<int, int> h;

    for (int num : nums) h[num] += 1;

    vector<int> freqs;
    freqs.reserve(h.size());
    unordered_map<int, vector<int>> h_rev;
    for (const auto& [num, freq] : h) {
      freqs.push_back(freq);
      h_rev[freq].push_back(num);
    }
    sort(freqs.begin(), freqs.end());
    vector<int> top_elems;
    while (k > 0) {
      if (h_rev[freqs.back()].size() == 0) {
        freqs.pop_back();
        continue;
      }
      top_elems.push_back(h_rev[freqs.back()].back());
      h_rev[freqs.back()].pop_back();
      k--;
    }
    for (int elem : top_elems) cout << elem << " ";
    cout << endl;
    return top_elems;
  }
};

int main() {
  Solution soln;
  vector<int> v1 = {1, 2, 2, 2};
  int k1 = 2;
  vector<int> s1 = {1,2};
  vector<int> s1_b = {2,1};
  vector<int> o1 = soln.topKFrequent(v1, k1);
  assert(o1 == s1 || o1 == s1_b);

  vector<int> v2 = {-1000, -999, 1000, 199, 199, -1000};
  int k2 = 2;
  vector<int> s2 = {-1000, 199};
  vector<int> o2 = soln.topKFrequent(v2, k2);
  sort(o2.begin(), o2.end());
  assert(o2 == s2);

  vector<int> v3 = {-1000, -999, -1000, -999, 1000, 199, 199, -1000};
  int k3 = 3;
  vector<int> s3 = {-1000, -999, 199};
  vector<int> o3 = soln.topKFrequent(v3, k3);
  sort(o3.begin(), o3.end());
  assert(o3 == s3);

  vector<int> v4 = {1, 3};
  int k4 = 1;
  vector<int> s4{3};
  vector<int> s4_b{1};
  vector<int> o4 = soln.topKFrequent(v4, k4);
  assert(o4 == s4 || o4 == s4_b);
  cout << "all tests passed";
}
