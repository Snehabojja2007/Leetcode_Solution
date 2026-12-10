class Solution {
public:
    string decryptMessage(string s) {
        stringstream ss(s);
        string token, ans;
        while(ss >> token){
            int idx = token.find('#');
            string word = token.substr(0,idx);
            int key = stoi(token.substr(idx+1))%26;
            for(char &c : word){
                c = 'a' + (c - 'a' - key + 26) % 26;
            }
            if(!ans.empty()) ans += ' ';
            ans += word;
        }
        return ans;
    }
};