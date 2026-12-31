class Solution {
  public:
    int minDecreasingSub(vector<int>& A) {
        // tails[i] = last (smallest) element of the i-th subsequence
        vector<int> tails;
        for (int x : A) {
            // first subsequence whose last element is strictly greater than x
            auto it = upper_bound(tails.begin(), tails.end(), x);
            if (it == tails.end())
                tails.push_back(x);   // start a new subsequence
            else
                *it = x;              // extend that subsequence
        }
        return tails.size();
    }
};