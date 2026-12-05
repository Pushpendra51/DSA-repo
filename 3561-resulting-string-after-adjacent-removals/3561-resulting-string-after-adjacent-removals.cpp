class Solution {
public:
    string resultingString(string s) {
        string st;

        for (char c : s) {
            if (!st.empty()) {
                char top = st.back();

                if (abs(c - top) == 1 || abs(c - top) == 25) {
                    st.pop_back();
                    continue;
                }
            }

            st.push_back(c);
        }

        return st;
    }
};