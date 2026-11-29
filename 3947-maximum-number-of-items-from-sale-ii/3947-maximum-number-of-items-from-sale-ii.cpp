class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> cnt(n + 1, 0);
        long long min_p = 2e9;
        for (auto& it : items) {
            cnt[it[0]]++;
            min_p = min(min_p, (long long)it[1]);
        }

        vector<int> mult(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (cnt[f] == 0) continue;
            for (int m = f; m <= n; m += f) {
                mult[f] += cnt[m];
            }
        }

        vector<pair<long long, long long>> v;
        for (auto& it : items) {
            long long f = it[0], p = it[1];
            long long g = mult[f] - 1;
            if (g > 0 && p < 2 * min_p) {
                v.push_back({p, g});
            }
        }

        sort(v.begin(), v.end());

        long long rem = budget;
        long long ans = 0;
        for (auto& [p, g] : v) {
            if (rem < p) break;
            long long take = min(g, rem / p);
            ans += take * 2;
            rem -= take * p;
        }

        ans += rem / min_p;
        return ans;
    }
};