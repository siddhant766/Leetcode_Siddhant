class Solution {
    int dp[41][41][2000];
    int n1, n2;

    bool dfs(int i, int j, int diff, const string& s1, const string& s2) {
        if (i == n1 && j == n2) return diff == 0;
        int& res = dp[i][j][diff + 1000];
        if (res != -1) return res;

        if (i < n1 && isdigit(s1[i])) {
            int num = 0;
            for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                num = num * 10 + (s1[k] - '0');
                if (dfs(k + 1, j, diff + num, s1, s2)) return res = 1;
            }
            return res = 0;
        }

        if (j < n2 && isdigit(s2[j])) {
            int num = 0;
            for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                num = num * 10 + (s2[k] - '0');
                if (dfs(i, k + 1, diff - num, s1, s2)) return res = 1;
            }
            return res = 0;
        }

        if (diff > 0 && j < n2) {
            return res = dfs(i, j + 1, diff - 1, s1, s2);
        }
        if (diff < 0 && i < n1) {
            return res = dfs(i + 1, j, diff + 1, s1, s2);
        }
        if (diff == 0 && i < n1 && j < n2 && s1[i] == s2[j]) {
            return res = dfs(i + 1, j + 1, 0, s1, s2);
        }

        return res = 0;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        n1 = s1.size();
        n2 = s2.size();
        memset(dp, -1, sizeof(dp));
        return dfs(0, 0, 0, s1, s2);
    }
};