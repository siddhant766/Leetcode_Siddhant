class Solution {
public:
    vector<int> p;
    
    int find(int x) {
        return p[x] == x ? x : p[x] = find(p[x]);
    }
    
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        p.resize(n);
        iota(p.begin(), p.end(), 0);
        vector<bool> res;
        
        for (auto& r : requests) {
            int u = find(r[0]), v = find(r[1]);
            bool ok = true;
            if (u != v) {
                for (auto& x : restrictions) {
                    int a = find(x[0]), b = find(x[1]);
                    if ((a == u && b == v) || (a == v && b == u)) {
                        ok = false;
                        break;
                    }
                }
            }
            if (ok) p[u] = v;
            res.push_back(ok);
        }
        
        return res;
    }
};