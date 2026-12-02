class Solution {
public:
    vector<int> p;

    int find(int x) {
        return p[x] == x ? x : p[x] = find(p[x]);
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        p.resize(n);
        iota(p.begin(), p.end(), 0);

        for (auto& e : pairs) {
            int u = find(e[0]), v = find(e[1]);
            if (u != v) p[u] = v;
        }

        unordered_map<int, vector<int>> mp;
        for (int i = 0; i < n; ++i) {
            mp[find(i)].push_back(i);
        }

        for (auto& [root, idx] : mp) {
            string chars;
            for (int i : idx) chars += s[i];
            sort(chars.begin(), chars.end());
            for (int i = 0; i < idx.size(); ++i) {
                s[idx[i]] = chars[i];
            }
        }

        return s;
    }
};