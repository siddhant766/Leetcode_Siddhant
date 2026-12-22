class Solution {
public:
    int minDeletion(string s, int k) {
        int f[26] = {0}, d = 0, ans = 0;
        for (char c : s) {
            if (++f[c - 'a'] == 1) d++;
        }
        if (d <= k) return 0;
        sort(f, f + 26);
        int rem = d - k;
        for (int i = 0; i < 26 && rem > 0; i++) {
            if (f[i] > 0) {
                ans += f[i];
                rem--;
            }
        }
        return ans;
    }
};