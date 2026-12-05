class Solution {
public:
    string resultingString(string s) {
        stack<char> st ;
        st.push(s[0]);
        for(int i = 1 ; i < s.size() ; i++){
            char topCh ;
            if(!st.empty()){
                topCh = st.top();
            }

            if(!st.empty() && (abs(s[i] - st.top()) == 1 || abs(s[i] - st.top()) == 25)) {
                st.pop();
            }
            else {
                st.push(s[i]);
            }         
        }

        string ans = "";
        while(!st.empty()){
            ans += st.top();
            st.pop();
        }

        reverse(ans.begin() , ans.end());

        return ans ;
    }
};