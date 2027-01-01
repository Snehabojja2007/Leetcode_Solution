class Solution {
public:
    int countGoodArrays(vector<int>& nums) {
        const long long MOD = 1e9 + 7;

        int n = nums.size();
        int maxi = *max_element(nums.begin(), nums.end());

        vector<vector<long long>> dp(n, vector<long long>(maxi + 2, 0));

        // Base case
        for (int x = 1; x <= nums[0]; x++) {
            dp[0][x] = 1;
        }

        // Tabulation
        for (int i = 1; i < n; i++) {
            for (int x = 1; x <= nums[i]; x++) {

                dp[i][x] = (
                    dp[i-1][x-1] +
                    dp[i-1][x] +
                    dp[i-1][x+1]
                ) % MOD;
            }
        }

        // Calculate final answer
        long long ans = 0;

        for (int x = 1; x <= nums[n-1]; x++) {
            ans = (ans + dp[n-1][x]) % MOD;
        }

        return (int)ans;
    }
};