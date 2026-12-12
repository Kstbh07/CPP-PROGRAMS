
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        int n = nums.size();

        long long original = max(
            1LL * nums[n - 1] * nums[n - 2] * nums[n - 3],
            1LL * nums[0] * nums[1] * nums[n - 1]
        );

        long long p1 = 1LL * nums[0] * nums[1];
        long long p2 = 1LL * nums[n - 1] * nums[n - 2];
        long long p3 = 1LL * nums[0] * nums[n - 1];

        long long bestPair = max({
            abs(p1), abs(p2), abs(p3)
        });

        long long replaced = bestPair * 100000LL;

        return max(original, replaced);
    }
};
