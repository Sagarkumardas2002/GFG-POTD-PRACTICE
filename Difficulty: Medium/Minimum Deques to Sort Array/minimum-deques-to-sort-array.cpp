
class Solution {
public:
    int minDeques(vector<int>& arr) {
        int n = arr.size();

        vector<int> sorted = arr;
        sort(sorted.begin(), sorted.end());

        vector<int> pos(n + 1);

        for (int i = 0; i < n; i++) {
            int rank = lower_bound(sorted.begin(),
                                   sorted.end(), arr[i])
                       - sorted.begin() + 1;

            pos[rank] = i + 1;
        }

        const int INF = n + 1;

        // Fenwick Tree for maximum query
        vector<int> bitMax(n + 1, 0);

        auto queryMax = [&](int i) {
            int ans = 0;

            while (i > 0) {
                ans = max(ans, bitMax[i]);
                i -= i & -i;
            }

            return ans;
        };

        auto updateMax = [&](int i, int val) {
            while (i <= n) {
                bitMax[i] = max(bitMax[i], val);
                i += i & -i;
            }
        };

        vector<int> L(n + 1, 0);

        // Find maximum smaller rank appearing earlier
        for (int x = 1; x <= n; x++) {
            L[x] = queryMax(pos[x] - 1);
            updateMax(pos[x], x);
        }

        // Fenwick Tree for minimum query
        vector<int> bitMin(n + 1, INF);

        auto queryMin = [&](int i) {
            int ans = INF;

            while (i > 0) {
                ans = min(ans, bitMin[i]);
                i -= i & -i;
            }

            return ans;
        };

        auto updateMin = [&](int i, int val) {
            while (i <= n) {
                bitMin[i] = min(bitMin[i], val);
                i += i & -i;
            }
        };

        vector<int> R(n + 1, INF);

        // Find minimum greater rank appearing earlier
        for (int x = n; x >= 1; x--) {
            R[x] = queryMin(pos[x] - 1);
            updateMin(pos[x], x);
        }

        // Calculate maximum valid ending position
        vector<int> best(n + 2, INF);

        for (int x = 1; x <= n; x++) {
            if (L[x] > 0) {
                best[L[x]] = min(best[L[x]], R[x]);
            }
        }

        // Suffix minimum
        for (int i = n - 1; i >= 1; i--) {
            best[i] = min(best[i], best[i + 1]);
        }

        vector<int> limit(n + 1, n);

        for (int i = 1; i <= n; i++) {
            if (best[i] != INF) {
                limit[i] = best[i] - 1;
            }
        }

        // DP using a priority queue
        // {minimum deque count, ending position}
        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        vector<int> dp(n + 1, INF);
        dp[0] = 0;

        for (int i = 1; i <= n; i++) {

            // Start a new interval at i
            pq.push({dp[i - 1], limit[i]});

            // Remove expired intervals
            while (!pq.empty() && pq.top().second < i) {
                pq.pop();
            }

            dp[i] = pq.top().first + 1;
        }

        return dp[n];
    }
};
