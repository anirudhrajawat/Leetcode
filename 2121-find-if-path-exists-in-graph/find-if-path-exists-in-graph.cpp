
class Solution {
public:
    bool dfs(int node, int destination,
             vector<vector<int>>& adj,
             vector<int>& vis) {

        if (node == destination)
            return true;

        vis[node] = 1;

        for (int next : adj[node]) {
            if (!vis[next]) {
                if (dfs(next, destination, adj, vis))
                    return true;
            }
        }

        return false;
    }

    bool validPath(int n, vector<vector<int>>& edges,
                   int source, int destination) {

        vector<vector<int>> adj(n);
        vector<int> vis(n, 0);

        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        return dfs(source, destination, adj, vis);
    }
};
