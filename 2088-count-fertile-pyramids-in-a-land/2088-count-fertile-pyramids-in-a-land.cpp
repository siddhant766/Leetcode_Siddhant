class Solution {
private:
    int countNormalPyramids(const vector<vector<int>>& grid, bool reverseRows) {
        int m = grid.size();
        int n = grid[0].size();
        if (m < 2 || n < 3) return 0;

        int total = 0;
        // Initialize prev with the starting base row
        vector<int> prev = reverseRows ? grid[0] : grid[m - 1];

        for (int i = 1; i < m; ++i) {
            int r = reverseRows ? i : (m - 1 - i);
            vector<int> curr = grid[r];

            for (int c = 1; c < n - 1; ++c) {
                if (curr[c] == 1) {
                    // Must check prev[c] as well so the center column isn't 0
                    curr[c] = 1 + min({prev[c - 1], prev[c], prev[c + 1]});
                    total += curr[c] - 1;
                }
            }
            prev = move(curr);
        }
        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        // Pass 1: Standard pyramids (bottom-to-top)
        // Pass 2: Inverse pyramids (top-to-bottom, without mutating grid)
        return countNormalPyramids(grid, false) + countNormalPyramids(grid, true);
    }
};