class Solution {
  public:
    int countSubarrays(vector<int>& arr, int l, int r) {
        // subarrays with max <= r, minus those with max <= l-1
        return atMost(arr, r) - atMost(arr, l - 1);
    }

  private:
    long long atMost(const vector<int>& arr, int k) {
        long long total = 0, len = 0;
        for (int x : arr) {
            len = (x <= k) ? len + 1 : 0;
            total += len;
        }
        return total;
    }
};