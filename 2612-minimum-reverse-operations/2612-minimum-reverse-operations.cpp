class Solution {
public:
    vector<int> minReverseOperations(int n, int p, vector<int>& banned, int k) {
        vector<int> ans(n, -1);
        set<int> even, odd;
        unordered_set<int> ban(banned.begin(), banned.end());
        for(int i=0; i<n; i++){
            if(i==p || ban.count(i)) continue;
            if(i%2 == 0) even.insert(i);
            else odd.insert(i);
        }
        queue<int> q;
        q.push(p);
        ans[p] = 0;
        while(!q.empty()){
            int curr = q.front();
            q.pop();
            int left = max(0, curr-k+1);
            int right = min(curr, n-k);
            int low = 2 * left + k - 1 - curr;
            int high = 2 * right + k - 1 - curr;
            set<int>& s = (low % 2 == 0) ? even : odd;
            auto it = s.lower_bound(low);
            while(it != s.end() && *it <= high){
                int next = *it;
                ans[next] = ans[curr] + 1;
                q.push(next);
                it = s.erase(it);
            }
        }
        return ans;
    }
};