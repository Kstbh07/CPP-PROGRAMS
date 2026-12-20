class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        long long ans = 0;

        // Contribution as maximum
        vector<int> st;

        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.back()] < nums[i])) {
                int mid = st.back();
                st.pop_back();

                int left = st.empty() ? -1 : st.back();
                int right = i;

                ans += 1LL * nums[mid] *
                       (mid - left) * (right - mid);
            }
            st.push_back(i);
        }

        // Contribution as minimum
        st.clear();

        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.back()] > nums[i])) {
                int mid = st.back();
                st.pop_back();

                int left = st.empty() ? -1 : st.back();
                int right = i;

                ans -= 1LL * nums[mid] *
                       (mid - left) * (right - mid);
            }

            st.push_back(i);
        }

        return ans;
    }
};