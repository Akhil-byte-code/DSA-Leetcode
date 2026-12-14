class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int total = count(grid);          // pyramids
        reverse(grid.begin(), grid.end());
        total += count(grid);             // inverse pyramids
        return total;
    }

private:
    int count(const vector<vector<int>>& g) {
        int m = g.size(), n = g[0].size();
        vector<vector<int>> dp = g;       // bottom row and edge columns stay as 0/1
        int res = 0;
        for (int i = m - 2; i >= 0; --i) {
            for (int j = 1; j < n - 1; ++j) {
                if (g[i][j] == 0) continue;
                dp[i][j] = 1 + min({dp[i + 1][j - 1], dp[i + 1][j], dp[i + 1][j + 1]});
                res += dp[i][j] - 1;      // heights 2..dp[i][j]
            }
        }
        return res;
    }
};
