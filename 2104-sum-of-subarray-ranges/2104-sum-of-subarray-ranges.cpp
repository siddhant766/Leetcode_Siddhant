class Solution {
public:
    long long subArrayRanges(vector<int>& a) {
        int n = a.size();
        long long res = 0;
        vector<int> st;

        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || a[st.back()] <= a[i])) {
                int j = st.back();
                st.pop_back();
                int k = st.empty() ? -1 : st.back();
                res += 1LL * a[j] * (i - j) * (j - k);
            }
            st.push_back(i);
        }

        st.clear();

        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || a[st.back()] >= a[i])) {
                int j = st.back();
                st.pop_back();
                int k = st.empty() ? -1 : st.back();
                res -= 1LL * a[j] * (i - j) * (j - k);
            }
            st.push_back(i);
        }

        return res;
    }
};