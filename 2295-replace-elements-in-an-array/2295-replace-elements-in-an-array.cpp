class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        int m = operations.size();
        unordered_map<int,int> mpp;
        for(int i=0; i<n; i++){
            mpp[nums[i]] = i;
        }
        for(auto &op : operations){
            int oldVal = op[0];
            int newVal = op[1];
            if(mpp.find(op[0]) != mpp.end()){
                int idx = mpp[op[0]];
                nums[idx] = op[1];
                mpp[newVal] = idx;
                mpp.erase(oldVal);
            }
        }
        return nums;
    }
};