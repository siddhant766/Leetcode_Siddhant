class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefN(n + 1, 0), prefC(n + 1, 0);
        
        for (int i = 0; i < n; ++i) {
            prefN[i + 1] = prefN[i] + nums[i];
            prefC[i + 1] = prefC[i] + cost[i];
        }
        
        long long totalC = prefC[n];
        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;
        
        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                long long cur = dp[j] 
                    + prefN[i] * (prefC[i] - prefC[j]) 
                    + (long long)k * (totalC - prefC[j]);
                dp[i] = min(dp[i], cur);
            }
        }
        
        return dp[n];
    }
};