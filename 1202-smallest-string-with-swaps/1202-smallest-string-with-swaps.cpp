class DisjointSet{
public: 
    vector<int> rank, parent, size;
    DisjointSet(int n){
        rank.resize(n+1,0);
        parent.resize(n+1);
        size.resize(n+1,1);
        for(int i=0; i<=n;i++){
            parent[i]=i;

        }
    }
    int findUPar(int node){
        if(node == parent[node])
            return node;
        return parent[node]=findUPar(parent[node]);
    }
    void unionByRank(int u,int v){
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u==ulp_v) return;
        if(rank[ulp_u]<rank[ulp_v]){
            parent[ulp_u]=ulp_v;
        }
        else if(rank[ulp_v]<rank[ulp_u]){
            parent[ulp_v]=ulp_u;
        }
        else{
            parent[ulp_u]=ulp_v;
            rank[ulp_v]++;
        }
    }
    void unionBySize(int u,int v){
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if(ulp_u == ulp_v) return;
        if(size[ulp_u]<size[ulp_v]){
            parent[ulp_u]=ulp_v;
            size[ulp_v]+=size[ulp_u];
        }else{
            parent[ulp_v]=ulp_u;
            size[ulp_u]+=size[ulp_v];
        }
    }
};
class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DisjointSet dsu(n);
        for(auto& pair : pairs){
            dsu.unionByRank(pair[0], pair[1]);
        }
        vector<int> root(n);
        for(int i=0; i<n; i++){
            root[i] = dsu.findUPar(i);
        }
        vector<string> letters(n);
        for(int i=0; i<n; i++){
            letters[root[i]] += s[i];
        }
        for(auto& chars : letters){
            sort(chars.begin(), chars.end(), greater{});
        }
        for (int i = 0; i < n; i++) {
            s[i] = letters[root[i]].back();
            letters[root[i]].pop_back();
        }
        return s;
    }
};