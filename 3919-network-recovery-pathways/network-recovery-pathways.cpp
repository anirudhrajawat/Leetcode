
class Solution {
public:
    int findMaxPathScore(vector<vector<int>>& edges, vector<bool>& online, long long k) {
        int n = online.size();

        vector<vector<pair<int, int>>> adj(n);
        vector<int> indegree(n, 0);

        for (auto &e : edges) {
            int u = e[0], v = e[1], w = e[2];

            adj[u].push_back({v, w});
            indegree[v]++;
        }

        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> topo;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            topo.push_back(u);

            for (auto &p : adj[u]) {
                int v = p.first;

                indegree[v]--;

                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        int low = 0, high = 1e9;
        int ans = -1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            vector<long long> dp(n, LLONG_MAX);
            dp[0] = 0;

            for (int u : topo) {
                if (dp[u] == LLONG_MAX)
                    continue;

                if (!online[u] && u != 0)
                    continue;

                for (auto &p : adj[u]) {
                    int v = p.first;
                    int w = p.second;

                    if (w < mid)
                        continue;

                    if (!online[v] && v != n - 1)
                        continue;

                    dp[v] = min(dp[v], dp[u] + w);
                }
            }

            if (dp[n - 1] <= k) {
                ans = mid;
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }

        return ans;
    }
};
