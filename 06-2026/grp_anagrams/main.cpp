
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <cassert>
#include <utility>
using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        // We don't need to do any checks here because vector at least contains one element
        unordered_map<string, vector<string>> m;
        // The point being get a string, sort it, Put the raw version in the hash map keyed on the sorted version
        for (const string& s : strs) {
            string s_sorted = s;
            sort(s_sorted.begin(), s_sorted.end());
            m[s_sorted].push_back(s);
        }
        vector<vector<string>> v;
        v.reserve(m.size());
        for (auto& entry : m) {
            v.push_back(std::move(entry.second));
        }
        return v;
    }
};

int main () {
    vector<string> t1{""};
    Solution soln;
    auto v1 = soln.groupAnagrams(t1);
    assert(v1.size() == 1 && v1[0].size() == 1 && v1[0][0] == "");

    vector<string> t2{"", ""};
    auto v2 = soln.groupAnagrams(t2);
    assert(v2.size() == 1 && v2[0].size() == 2 && v2[0][0] == "" && v2[0][1] == "");

}
