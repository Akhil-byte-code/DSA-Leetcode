class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) return false;

        const int BAD = -1;
        vector<int> pre(n + 1, BAD), suf(n + 1, BAD);

        // pre[i]: next free index in t after matching s[0..i-1] earliest
        pre[0] = 0;
        int p = 0;
        for (int i = 0; i < n; i++) {
            if (pre[i] == BAD) break;
            while (p < m && t[p] != s[i]) p++;
            if (p == m) break;
            pre[i + 1] = ++p;
        }
        if (pre[n] != BAD) return true; // already a subsequence

        // suf[i]: latest start index in t so that s[i..] fits in t[suf[i]..]
        suf[n] = m;
        int q = m;
        for (int i = n - 1; i >= 0; i--) {
            if (suf[i + 1] == BAD) break;
            q--;
            while (q >= 0 && t[q] != s[i]) q--;
            if (q < 0) break;
            suf[i] = q;
        }

        for (int i = 0; i < n; i++) {
            if (pre[i] == BAD || suf[i + 1] == BAD) continue;
            if (pre[i] < suf[i + 1]) return true;
        }
        return false;
    }
};
