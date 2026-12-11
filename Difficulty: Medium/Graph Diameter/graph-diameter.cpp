
class Solution {
  public:
    pair<int, int> bfs(int src, vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> vis(n, 0);
        queue<pair<int, int>> q;

        q.push({src, 0});
        vis[src] = 1;

        int farthestNode = src;
        int maxDist = 0;

        while (!q.empty()) {
            auto [node, dist] = q.front();
            q.pop();

            if (dist > maxDist) {
                maxDist = dist;
                farthestNode = node;
            }

            for (int child : adj[node]) {
                if (!vis[child]) {
                    vis[child] = 1;
                    q.push({child, dist + 1});
                }
            }
        }

        return {farthestNode, maxDist};
    }

    int diameter(vector<vector<int>>& adj) {
        auto first = bfs(0, adj);
        auto second = bfs(first.first, adj);

        return second.second;
    }
};
