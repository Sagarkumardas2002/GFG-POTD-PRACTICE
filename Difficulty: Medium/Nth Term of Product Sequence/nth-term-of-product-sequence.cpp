class Solution {
    static const long long M = 1000000007;

    long long power(long long b, long long e) {
        long long res = 1;
        while (e > 0) {
            if (e & 1) res = res * b % M;
            b = b * b % M;
            e >>= 1;
        }
        return res;
    }

  public:
    int findNthTerm(int n, vector<int>& arr) {
        int k = arr.size();
        vector<long long> f(n + 1);
        long long prod = 1;

        for (int i = 0; i < k; i++) {
            f[i] = arr[i] % M;
            prod = prod * f[i] % M;
        }

        for (int i = k; i <= n; i++) {
            f[i] = prod;
            // add f[i] to the window, remove f[i-k]
            prod = prod * f[i] % M * power(f[i - k], M - 2) % M;
        }

        // if n == k-1, this returns the given term
        return f[n];
    }
};