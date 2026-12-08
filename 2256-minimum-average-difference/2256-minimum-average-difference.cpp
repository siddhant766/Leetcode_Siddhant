class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long tot = 0;
        for (int x : nums) tot += x;
        
        long long cur = 0, mn = LLONG_MAX;
        int ans = 0;
        
        for (int i = 0; i < n; ++i) {
            cur += nums[i];
            long long l = cur / (i + 1);
            long long r = (i == n - 1) ? 0 : (tot - cur) / (n - i - 1);
            long long d = abs(l - r);
            
            if (d < mn) {
                mn = d;
                ans = i;
            }
        }
        
        return ans;
    }
};