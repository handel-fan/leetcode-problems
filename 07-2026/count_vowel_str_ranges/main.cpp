#include<vector>
#include<string>
#include<cassert>
#include<iostream>
using namespace std;


class Solution {
public:
  vector<int> vowelStrings(vector<string>& words, vector<vector<int>>& queries) {
    vector<int> ans;
    ans.reserve(queries.size());

    for (int o = 0; o < queries.size(); o++) {
      int i1 = queries[o][0];
      int i2 = queries[o][1];
      int count = 0;
      for (; i1 <= i2; i1++) {
        if (str_start_end_vowel(words[i1])) {
          count++;
        }
      }
      ans.push_back(count);
      cout << "printing ans for " << o << "th iteration\n";
      cout << ans[o];
      cout << "\ndone printing ans\n\n";

    }

    return ans;
  }

  bool str_start_end_vowel(string s) {
    string vowels = "aeiou";
    return vowels.contains(s.front()) && vowels.contains(s.back());
  }
};

int main() {
  Solution soln;

  // ####################################################################################################
  // Test 1
  // ####################################################################################################

  vector<string> w1 = {"", "aea", "bba", "aet", "a"};
  vector<vector<int>> q1 = {{0, 0}, {0, 1}, {3, 4}};
  vector<int> a1 = soln.vowelStrings(w1, q1);
  cout << "printing a1\n";
  for (int i : a1) cout << i;
  cout << "\n";

  assert((a1 == vector<int>{0, 1, 1}));

  
  // ####################################################################################################
  // Test 2 - smallest possible input
  // ####################################################################################################
  vector<string> w2 = {""};
  vector<vector<int>> q2 = {{0,0}};
  vector<int> a2 = soln.vowelStrings(w2, q2);
  cout << "printing a2\n";
  for (int i : a2) cout << i;
  cout << "\n";
  assert((a2 == vector<int>{0}));

  // ####################################################################################################
  // Test 3 - 0 prefix suffix vowels
  // ####################################################################################################
  vector<string> w3 = {"", "bab", "bbb", "ddddadd"};
  vector<vector<int>> q3 = {{0,0}, {0, 3}};
  vector<int> a3 = soln.vowelStrings(w3, q3);
  cout << "printing a3\n";
  for (int i : a3) cout << i;
  cout << "\n";
  assert((a3 == vector<int>{0, 0}));

  // ####################################################################################################
  // Test 4 - all matches
  // ####################################################################################################
  vector<string> w4 = {"a", "aeai", "ade", "aaa"};
  vector<vector<int>> q4 = {{0,0}, {0, 3}};
  vector<int> a4 = soln.vowelStrings(w4, q4);
  cout << "printing a4\n";
  for (int i : a4) cout << i;
  cout << "\n";
  assert((a4 == vector<int>{1, 4}));



  
}
