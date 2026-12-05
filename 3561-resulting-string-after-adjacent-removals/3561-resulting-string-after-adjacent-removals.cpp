class Solution {
public:
    string resultingString(string s) {
        stack<int> st;
        int n = s.size();
        for(int i=0; i<n; i++){
            if(!st.empty()){
                if(s[i] == 'a' && st.top() == 25) st.pop();
                else if(s[i] == 'z' && st.top() == 0) st.pop();
                else if(st.top() == s[i]-'a'-1 || st.top() == s[i]-'a'+1){
                    st.pop();
                }else{
                    st.push(s[i]-'a');
                }
            }
            else{
                st.push(s[i]-'a');
            }
        }
        string str = "";
        while(!st.empty()){
            int ele = st.top();
            st.pop();
            char ch = ele + 'a';
            str += ch;
        }
        reverse(str.begin(), str.end());
        return str;
    }
};