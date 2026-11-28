
class Solution {
  public:
    bool dfs(vector<vector<int>> &adj, int node, int v, vector<bool> &visited) {
        if (node == v) {
            return true;
        }

        visited[node] = true;

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                if (dfs(adj, neighbor, v, visited)) {
                    return true;
                }
            }
        }

        return false;
    }

    bool checkPath(vector<vector<int>> &adj, int u, int v) {
        int n = adj.size();
        vector<bool> visited(n, false);

        return dfs(adj, u, v, visited);
    }
};
