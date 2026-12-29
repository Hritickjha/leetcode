class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // pre[v] = bitmask of nodes that must come before v
        vector<int> pre(n, 0);
        for (const auto& e : edges) {
            pre[e[1]] |= 1 << e[0];
        }

        // dp[mask] = best profit when the nodes in mask fill the first positions
        vector<int> dp(1 << n, -1);
        dp[0] = 0;

        for (int mask = 0; mask < (1 << n); ++mask) {
            if (dp[mask] < 0) continue;  // unreachable state

            int pos = __builtin_popcount(mask) + 1;
            int remaining = ((1 << n) - 1) ^ mask;

            while (remaining) {
                int v = __builtin_ctz(remaining);
                remaining &= remaining - 1;

                if ((mask & pre[v]) != pre[v]) continue;  // prerequisites missing

                int next = mask | (1 << v);
                dp[next] = max(dp[next], dp[mask] + score[v] * pos);
            }
        }

        return dp[(1 << n) - 1];
    }
};