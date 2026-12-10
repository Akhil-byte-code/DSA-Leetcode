class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        vector<int> pos(1000001, -1);          // value -> index in nums

        for (int i = 0; i < (int)nums.size(); i++) {
            pos[nums[i]] = i;
        }

        for (auto& op : operations) {
            int from = op[0], to = op[1];
            int idx = pos[from];
            nums[idx] = to;
            pos[to] = idx;
            pos[from] = -1;                     // optional cleanup
        }

        return nums;
    }
};
