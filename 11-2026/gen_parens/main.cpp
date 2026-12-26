class Solution {
public:
  vector<string> generateParentheses(int n) {
    if (n == 1) return {"()"};

    vector<string>* v = new vector<string>();
    helper(0, n, v);
    return v;
  }

   helper(int level, int closed_parens_left, vector<string>* v) {
    if ()
  }
};
