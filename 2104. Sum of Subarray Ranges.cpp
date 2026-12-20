class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        return sumOfExtremes(nums, n, true) - sumOfExtremes(nums, n, false);
    }

private:
    // isMax = true  -> sum of subarray maximums
    // isMax = false -> sum of subarray minimums
    long long sumOfExtremes(const vector<int>& nums, int n, bool isMax) {
        long long total = 0;
        vector<int> st;
        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n ||
                    (isMax ? nums[st.back()] <= nums[i]    // right side: non-strict
                           : nums[st.back()] >= nums[i]))) {
                int mid = st.back();
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                total += (long long)nums[mid] * (mid - left) * (i - mid);
            }
            st.push_back(i);
        }
        return total;
    }
};
