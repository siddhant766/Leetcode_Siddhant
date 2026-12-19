class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string p;
        for (auto& w : words) {
            p += w;
            if (p == s) return true;
            if (p.size() >= s.size()) return false;
        }
        return false;
    }
};