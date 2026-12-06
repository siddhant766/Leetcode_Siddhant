class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> g;
        unordered_map<int, int> deg;
        
        for (auto& p : pairs) {
            g[p[0]].push_back(p[1]);
            deg[p[0]]++;
            deg[p[1]]--;
        }
        
        int st = pairs[0][0];
        for (auto& [u, d] : deg) {
            if (d == 1) {
                st = u;
                break;
            }
        }
        
        vector<int> path;
        auto dfs = [&](auto& self, int u) -> void {
            while (!g[u].empty()) {
                int v = g[u].back();
                g[u].pop_back();
                self(self, v);
            }
            path.push_back(u);
        };
        
        dfs(dfs, st);
        reverse(path.begin(), path.end());
        
        vector<vector<int>> res;
        res.reserve(pairs.size());
        for (int i = 0; i + 1 < path.size(); ++i) {
            res.push_back({path[i], path[i + 1]});
        }
        
        return res;
    }
};