class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& graph, vector<int>& degrees) {
            vector<int> sorted;
            queue<int> q;
            for (int i = 0; i < degrees.size(); ++i) {
                if (degrees[i] == 0) {
                    q.push(i);
                }
            }
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                sorted.push_back(u);
                for (int v : graph[u]) {
                    degrees[v]--;
                    if (degrees[v] == 0) {
                        q.push(v);
                    }
                }
            }
            return sorted.size() == graph.size() ? sorted : vector<int>();
        };
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        //assign groups for groups having -1
        for(int i=0; i<n; i++){
            if(group[i] == -1){
                group[i] = m++;
            }
        }
        // arrange graph and degrees
        vector<vector<int>> graph(n), groupGraph(m);
        vector<int> degrees(n,0), groupDegree(m,0);
        for(int i=0; i<n; i++){
            for(int j : beforeItems[i]){
                graph[j].push_back(i);
                degrees[i]++;
                if(group[i] != group[j]){
                    groupGraph[group[j]].push_back(group[i]);
                    groupDegree[group[i]]++;
                }
            }
        }
        // toposort both
        vector<int> itemsSorted = topoSort(graph, degrees);
        vector<int> groupsSorted = topoSort(groupGraph, groupDegree);
        //if cycle exists
        if(itemsSorted.empty() || groupsSorted.empty()) return {};
        //return the answer
        vector<int> order;
        unordered_map<int, vector<int>> groupItems;
        for(int v : itemsSorted){
            groupItems[group[v]].push_back(v);
        }
        for(int group : groupsSorted){
            for(int item : groupItems[group]){
                order.push_back(item);
            }
        }
        return order;
    }
};