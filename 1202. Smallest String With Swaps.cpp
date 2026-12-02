class Solution {
    vector<int> p;

    int find(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];          // path halving
            x = p[x];
        }
        return x;
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        p.resize(n);
        iota(p.begin(), p.end(), 0);

        // 1. Union all pairs
        for (auto& e : pairs) {
            int a = find(e[0]), b = find(e[1]);
            if (a != b) p[a] = b;
        }

        // 2. Group indices by root (pushed in increasing order)
        vector<vector<int>> groups(n);
        for (int i = 0; i < n; i++) groups[find(i)].push_back(i);

        // 3. Sort each group's characters and write them back
        for (auto& g : groups) {
            if (g.size() < 2) continue;
            string t;
            t.reserve(g.size());
            for (int i : g) t += s[i];
            sort(t.begin(), t.end());
            for (size_t k = 0; k < g.size(); k++) s[g[k]] = t[k];
        }
        return s;
    }
};
