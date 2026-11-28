
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> freq(n + 1, 0);
        vector<int> multiples(n + 1, 0);

        int minPrice = INT_MAX;

        // Count frequency of each factor
        for (auto &item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, item[1]);
        }

        // Count how many factors are multiples of each factor
        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i) {
                multiples[i] += freq[j];
            }
        }

        // Sort items by price
        sort(items.begin(), items.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        long long ans = 0;
        long long remaining = budget;

        for (auto &item : items) {
            int factor = item[0];
            int price = item[1];

            // No benefit over buying two cheapest items
            if (price >= 2LL * minPrice)
                break;

            // Exclude the current item itself
            int freeCount = multiples[factor] - 1;

            // Maximum profitable purchases
            long long take = min(
                (long long)freeCount,
                remaining / price
            );

            ans += 2 * take;
            remaining -= take * price;
        }

        // Spend remaining budget on cheapest item
        ans += remaining / minPrice;

        return (int)ans;
    }
};
