class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);

        for (auto& e : edges) {
            int u = e[0], v = e[1];
            pre[v] |= (1 << u);
        }

        int total = 1 << n;
        vector<long long> dp(total, -1);

        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {
            if (dp[mask] == -1) continue;

            int pos = __builtin_popcount((unsigned)mask) + 1;

            int available = (total - 1) ^ mask;

            while (available) {
                int bit = available & -available;
                available -= bit;

                int v = __builtin_ctz((unsigned)bit);

                if ((mask & pre[v]) == pre[v]) {
                    int nextMask = mask | bit;

                    long long profit = dp[mask] + 1LL * score[v] * pos;

                    dp[nextMask] = max(dp[nextMask], profit);
                }
            }
        }

        return dp[total - 1];
    }
};