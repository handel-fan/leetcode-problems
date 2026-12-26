
#include <algorithm>
#include <cstddef>
#include <map>
#include <unordered_map>
#include <vector>
using namespace std;

vector<int> sort_bugs(vector<int> bugs) {
  unordered_map<int, int> freq_map;
  for (int b : bugs) {
    freq_map[b]++;
  }

  map<int, vector<int>> rev_freq;
  for (const auto &[num, freq] : freq_map) {
    rev_freq[freq].push_back(num);
  }

  vector<int> v;
  for (const auto &[freq, num_list] : rev_freq) {
    sort(num_list.begin(), num_list.end());

    for (int n : num_list) {
      v.insert(v.end(), freq, n);
    }
  }
  return v;
}

int main() {}
