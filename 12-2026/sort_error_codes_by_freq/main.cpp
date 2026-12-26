#include <iostream>
#include <cassert>
#include <map>
#include <unordered_map>
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public: 
  vector<int> sortErrorCodesByFrequency(vector<int> &codes) {
    unordered_map<int, int> freq;
    for (const int &code : codes) {
      // unordered_map and map have their own special implementation of []
      // operator, which checks if key exists, if not, creates it with default
      // value
      freq[code]++;
    }
    map<int, vector<int>> rev_freq;
    for (const auto &[code, frequency]: freq) {
      rev_freq[frequency].push_back(code);
    }

    vector<int> v;
    for (auto &[frequency, bucket] : rev_freq) {
      sort(bucket.begin(), bucket.end(), std::greater<int>());
      for (const int& elem : bucket) {
        v.insert(v.end(), frequency, elem);
      }
    }
    return v;
  }
};

int main(int argc, char **argv) {
  Solution soln;
  // Test the output requirements:
  // 1. Every element must exist in its original multiplicity
  // 2. List must be in increasing frequency order
  // 3. For resulting ties, use descending order of number magnitude
  vector<int> v1{2, 3, 4, 2, 8, 8};
  vector<int> v1a{4, 3, 8, 8, 2, 2};
  vector<int> v1e = soln.sortErrorCodesByFrequency(v1);
  for (const auto& sorted_code : v1e) {
    cout << sorted_code << endl;
  }
  assert(soln.sortErrorCodesByFrequency(v1) == v1a);
};
