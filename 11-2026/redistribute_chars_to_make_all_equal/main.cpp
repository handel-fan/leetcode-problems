#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>

using namespace std;

class Solution {
public:
    bool makeEqual(vector<string>& words) {
        unordered_map<char, int> m;
        for (const string& word : words) {
            for (const auto& c : word) {
                m[c]++;
            }
        }
        for (const auto &[key, value] : m) {
            if (value % words.size() != 0) {
                return false;
            }
        }
        return true;
    }
};

int main() {
  Solution soln;
  vector<string> v1{"aaa", "bbbbbb", "ccc"};
  vector<string> v2{"aa", "bbbbbb", "ccc"};
  cout << "Answer to v1: " << soln.makeEqual(v1) << "\n";
  cout << "Answer to v2: " << soln.makeEqual(v2) << "\n";;
}
