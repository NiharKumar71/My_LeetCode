class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> indegree, outdegree;

        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            outdegree[p[0]]++;
            indegree[p[1]]++;
        }

        int start = pairs[0][0];

        for (auto& [node, out] : outdegree) {
            if (out - indegree[node] == 1) {
                start = node;
                break;
            }
        }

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
                path.push_back(u);
                st.pop();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;

        for (int i = 1; i < path.size(); i++) {
            ans.push_back({path[i - 1], path[i]});
        }

        return ans;
    }
};