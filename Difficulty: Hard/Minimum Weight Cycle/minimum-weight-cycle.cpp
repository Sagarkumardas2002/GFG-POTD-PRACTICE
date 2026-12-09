
class Solution {
public:
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        int n = adj.size();
        const int INF = 1e9;
        int ans = INF;

        for (int u = 0; u < n; u++) {
            for (auto &edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];

                // Dijkstra from u to v, ignoring this edge
                vector<int> dist(n, INF);
                priority_queue<
                    pair<int, int>,
                    vector<pair<int, int>>,
                    greater<pair<int, int>>
                > pq;

                dist[u] = 0;
                pq.push({0, u});

                while (!pq.empty()) {
                    auto [d, node] = pq.top();
                    pq.pop();

                    if (d > dist[node])
                        continue;

                    for (auto &e : adj[node]) {
                        int next = e[0];
                        int wt = e[1];

                        // Ignore the selected edge in both directions
                        if ((node == u && next == v && wt == w) ||
                            (node == v && next == u && wt == w))
                            continue;

                        if (dist[node] + wt < dist[next]) {
                            dist[next] = dist[node] + wt;
                            pq.push({dist[next], next});
                        }
                    }
                }

                if (dist[v] != INF) {
                    ans = min(ans, dist[v] + w);
                }
            }
        }

        return ans;
    }
};
