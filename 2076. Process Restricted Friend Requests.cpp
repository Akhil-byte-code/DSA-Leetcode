class Solution {
public:
    vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; // path compression (halving)
            x = parent[x];
        }
        return x;
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;

        vector<bool> result;
        result.reserve(requests.size());

        for (auto& req : requests) {
            int pu = find(req[0]);
            int pv = find(req[1]);

            if (pu == pv) {
                result.push_back(true);
                continue;
            }

            bool ok = true;
            for (auto& r : restrictions) {
                int px = find(r[0]);
                int py = find(r[1]);
                if ((px == pu && py == pv) || (px == pv && py == pu)) {
                    ok = false;
                    break;
                }
            }

            if (ok) parent[pu] = pv; // union
            result.push_back(ok);
        }
        return result;
    }
};
