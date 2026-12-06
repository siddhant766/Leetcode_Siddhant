class Solution {
public:
    string resultingString(string s) {
        string r;
        for (char c : s) {
            if (!r.empty() && (abs(r.back() - c) == 1 || abs(r.back() - c) == 25)) {
                r.pop_back();
            } else {
                r.push_back(c);
            }
        }
        return r;
    }
};