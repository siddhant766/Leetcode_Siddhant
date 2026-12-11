class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) return false;

        // pref[i]: earliest index in t matching s[i]
        vector<int> pref(n, m);
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) {
                ++j;
            }
            if (j < m) {
                pref[i] = j;
                ++j;
            } else {
                break;
            }
        }

        // Already a subsequence without any replacement
        if (pref[n - 1] < m) return true;

        // suff[i]: latest index in t matching s[i]
        vector<int> suff(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) {
                --j;
            }
            if (j >= 0) {
                suff[i] = j;
                --j;
            } else {
                break;
            }
        }

        // Try replacing s[i] for each index i
        for (int i = 0; i < n; ++i) {
            int leftEnd = (i == 0) ? -1 : pref[i - 1];
            int rightStart = (i == n - 1) ? m : suff[i + 1];

            if (leftEnd < m && rightStart >= 0 && leftEnd + 1 < rightStart) {
                return true;
            }
        }

        return false;
    }
};