class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> deg;              // out - in

        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            deg[p[0]]++;
            deg[p[1]]--;
        }

        int start = pairs[0][0];                  // default: circuit case
        for (auto& [node, d] : deg) {
            if (d == 1) { start = node; break; }  // path case
        }

        // Iterative Hierholzer (avoids recursion depth issues for 1e5 edges)
        vector<int> path;
        stack<int> st;
        st.push(start);
        while (!st.empty()) {
            int u = st.top();
            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                st.push(v);
            } else {
                path.push_back(u);                // node is "finished"
                st.pop();
            }
        }
        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); i++)
            ans.push_back({path[i], path[i + 1]});
        return ans;
    }
};
