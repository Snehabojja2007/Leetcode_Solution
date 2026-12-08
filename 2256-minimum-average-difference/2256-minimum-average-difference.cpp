class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        vector<long long> prefix(n);
        prefix[0] = nums[0];
        for(int i=1; i<n; i++){
            prefix[i] = nums[i] + prefix[i-1];
        }
        long long mini = LLONG_MAX;
        int ans = 0;
        for(int i=0; i<n; i++){
            long long first = prefix[i] / (i+1);
            long long second = 0;
            if(i != n-1) 
                second = (prefix[n-1] - prefix[i]) / (n-i-1);
            long long diff = abs(first - second);
            if(mini > diff){
                mini = diff;
                ans = i;
            }
        }
        return ans;
    }
};