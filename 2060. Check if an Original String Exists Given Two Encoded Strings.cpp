class Solution {
    string a, b;
    int n, m;
    bitset<2000> seen[41][41];

    // d > 0: s1 is ahead by d wildcard chars, d < 0: s2 is ahead
    bool dfs(int i, int j, int d) {
        if (i == n && j == m) return d == 0;
        if (seen[i][j][d + 1000]) return false;
        seen[i][j][d + 1000] = true;

        // Expand digits in s1 (only when s1 is not already ahead)
        if (d <= 0 && i < n && isdigit(a[i])) {
            int num = 0;
            for (int k = i; k < n && isdigit(a[k]); k++) {
                num = num * 10 + (a[k] - '0');
                if (dfs(k + 1, j, d + num)) return true;
            }
        }
        // Expand digits in s2 (only when s2 is not already ahead)
        else if (d >= 0 && j < m && isdigit(b[j])) {
            int num = 0;
            for (int k = j; k < m && isdigit(b[k]); k++) {
                num = num * 10 + (b[k] - '0');
                if (dfs(i, k + 1, d - num)) return true;
            }
        }
        // s1's letter is absorbed by a wildcard from s2
        else if (d < 0) {
            if (i < n && !isdigit(a[i])) return dfs(i + 1, j, d + 1);
        }
        // s2's letter is absorbed by a wildcard from s1
        else if (d > 0) {
            if (j < m && !isdigit(b[j])) return dfs(i, j + 1, d - 1);
        }
        // No pending wildcards: letters must match
        else if (i < n && j < m && a[i] == b[j]) {
            return dfs(i + 1, j + 1, 0);
        }
        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = s1;
        b = s2;
        n = a.size();
        m = b.size();
        return dfs(0, 0, 0);
    }
};
