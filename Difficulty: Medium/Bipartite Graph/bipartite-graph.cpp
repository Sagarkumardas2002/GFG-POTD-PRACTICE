class Solution {
  public:
    bool isBipartite(vector<vector<int>> &adj) {
        int n = adj.size();
        vector<int> color(n, -1);   // -1 = uncolored, 0 / 1 = two colors

        for (int start = 0; start < n; start++) {
            if (color[start] != -1) continue;   // already colored

            queue<int> q;
            q.push(start);
            color[start] = 0;

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                for (int v : adj[u]) {
                    if (color[v] == -1) {
                        color[v] = 1 - color[u];   // opposite color
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        return false;              // conflict → odd cycle
                    }
                }
            }
        }
        return true;
    }
};