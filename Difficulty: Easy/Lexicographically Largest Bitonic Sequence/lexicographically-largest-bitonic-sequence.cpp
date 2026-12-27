class Solution {
  public:
    vector<int> bitonicArray(int n, int l, int r) {
        long long d = (long long)r - l;

        // Not enough distinct values in the range
        if (d == 0 || n > 2 * d + 1) {
            return {-1};
        }

        // Length of the increasing part, including the peak
        int k = (int)max(2LL, n - d);

        vector<int> res;
        res.reserve(n);

        // Strictly increasing part, ending at r
        for (int i = k - 1; i >= 0; i--) {
            res.push_back(r - i);
        }

        // Strictly decreasing part, after the peak
        for (int i = 1; i <= n - k; i++) {
            res.push_back(r - i);
        }

        return res;
    }
};