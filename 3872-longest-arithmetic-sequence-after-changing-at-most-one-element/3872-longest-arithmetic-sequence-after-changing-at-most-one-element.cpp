class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> L(n, 1), R(n, 1);

        L[1] = 2;
        for (int i = 2; i < n; i++) {
            L[i] = (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) ? L[i - 1] + 1 : 2;
        }

        R[n - 2] = 2;
        for (int i = n - 3; i >= 0; i--) {
            R[i] = (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) ? R[i + 1] + 1 : 2;
        }

        int ans = 2;
        for (int i = 0; i < n; i++) {
            ans = max(ans, L[i]);
            if (i > 0) ans = max(ans, L[i - 1] + 1);
            if (i + 1 < n) ans = max(ans, R[i + 1] + 1);

            if (i > 0 && i + 1 < n && (nums[i + 1] - nums[i - 1]) % 2 == 0) {
                int d = (nums[i + 1] - nums[i - 1]) / 2;
                int leftLen = (i >= 2 && nums[i - 1] - nums[i - 2] == d) ? L[i - 1] : 1;
                int rightLen = (i + 2 < n && nums[i + 2] - nums[i + 1] == d) ? R[i + 1] : 1;
                ans = max(ans, leftLen + 1 + rightLen);
            }
        }
        return ans;
    }
};