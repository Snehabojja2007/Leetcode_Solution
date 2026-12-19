class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int n = s.size();
        int i = 0;
        for(const string &w : words){
            int len = w.size();
            if(i + len > n) return false;
            for(int j = 0; j < len; j++){
                if(s[i + j] != w[j]) return false;
            }
            i += len;
            if(i == n) return true;
        }
        return false;
    }
};