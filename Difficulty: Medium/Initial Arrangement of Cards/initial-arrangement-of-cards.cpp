class Solution {
  public:
    vector<int> rotation(int n) {
        vector<int> bit(n + 1), res(n);

        // Every position is empty: each has value 1
        for (int i = 1; i <= n; i++)
            bit[i] = i & -i;

        int LOG = 1;
        while ((LOG << 1) <= n) LOG <<= 1;

        int idx = 0;  // 0-based index among the empty positions

        for (int k = 1; k <= n; k++) {
            int m = n - k + 1;        // empty positions left
            idx = (idx + k) % m;

            // Find the (idx+1)-th empty position
            int pos = 0, need = idx + 1;
            for (int step = LOG; step > 0; step >>= 1) {
                if (pos + step <= n && bit[pos + step] < need) {
                    pos += step;
                    need -= bit[pos];
                }
            }

            res[pos] = k;  // 0-based position in the result

            // Mark it as filled (1-based index is pos+1)
            for (int i = pos + 1; i <= n; i += i & -i)
                bit[i]--;
        }

        return res;
    }
};