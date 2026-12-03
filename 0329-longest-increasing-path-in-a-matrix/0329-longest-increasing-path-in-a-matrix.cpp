class Solution {
public:
    vector<int> khAlgo(vector<vector<int>>& adj, vector<int>& inDeg) {
        queue<int> q;
        vector<int> order;
        for (int i = 0; i < inDeg.size(); i++) {
            if (inDeg[i] == 0)
                q.push(i);
        }

        while (!q.empty()) {
            int node = q.front();
            order.push_back(node);
            q.pop();

            for (int neighbor : adj[node]) {
                inDeg[neighbor]--;
                if (inDeg[neighbor] == 0)
                    q.push(neighbor);
            }
        }

        return order;
    }

    int longestIncreasingPath(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int m = matrix[0].size();
        vector<vector<int>> adj(n * m);
        vector<int> inDeg(n * m, 0);
        int dir[5] = {0, -1, 0, 1, 0};

        // Build graph
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int k = 0; k < 4; k++) {
                    int r = i + dir[k];
                    int c = j + dir[k + 1];
                    if (r >= 0 && r < n && c >= 0 && c < m &&
                        matrix[i][j] < matrix[r][c]) {
                        adj[i * m + j].push_back(r * m + c);
                        inDeg[r * m + c]++;
                    }
                }
            }
        }

        vector<int> order = khAlgo(adj, inDeg);
        vector<int> dp(n * m, 1);

        for (int node : order) {
            for (int neighbor : adj[node]) {
                dp[neighbor] = max(dp[neighbor], dp[node] + 1);
            }
        }

        return *max_element(dp.begin(), dp.end());
    }
};