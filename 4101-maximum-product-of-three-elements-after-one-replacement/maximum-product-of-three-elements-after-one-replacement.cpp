class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        const long long M = 100000;

        // Candidate elements: up to 4 smallest and 4 largest (by value)
        vector<long long> cand;
        for (int i = 0; i < min(n, 4); i++) cand.push_back(nums[i]);
        for (int i = max(4, n - 4); i < n; i++) cand.push_back(nums[i]);

        // Also include the elements with smallest absolute value
        // (needed for the most-negative-product case when signs are equal)
        vector<long long> byAbs(nums.begin(), nums.end());
        sort(byAbs.begin(), byAbs.end(), [](long long a, long long b) {
            return llabs(a) < llabs(b);
        });
        for (int i = 0; i < min(n, 4); i++) cand.push_back(byAbs[i]);

        // Note: cand may contain duplicates of the same index; that's fine for
        // value-based pairing only if n is small, so handle by index instead.
        // To stay correct, use index-based candidates:
        vector<int> idx;
        for (int i = 0; i < min(n, 4); i++) idx.push_back(i);
        for (int i = max(4, n - 4); i < n; i++) idx.push_back(i);

        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return llabs((long long)nums[a]) < llabs((long long)nums[b]);
        });
        for (int i = 0; i < min(n, 4); i++) idx.push_back(order[i]);

        sort(idx.begin(), idx.end());
        idx.erase(unique(idx.begin(), idx.end()), idx.end());

        long long maxPair = LLONG_MIN, minPair = LLONG_MAX;
        for (size_t i = 0; i < idx.size(); i++) {
            for (size_t j = i + 1; j < idx.size(); j++) {
                long long p = (long long)nums[idx[i]] * nums[idx[j]];
                maxPair = max(maxPair, p);
                minPair = min(minPair, p);
            }
        }

        return M * max(maxPair, -minPair);
    }
};