class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        vector<int> left(n, -1), right(n, m);

        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && s[i] != t[j]) j++;

            if (j == m) break;

            left[i] = j++;
        }

        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j]) j--;

            if (j < 0) break;

            right[i] = j--;
        }

        for (int i = 0; i < n; i++) {
            int l = (i == 0) ? -1 : left[i - 1];
            int r = (i == n - 1) ? m : right[i + 1];

            bool prefixOK = (i == 0 || left[i - 1] != -1);
            bool suffixOK = (i == n - 1 || right[i + 1] != m);

            if (prefixOK && suffixOK && l + 1 < r)
                return true;
        }

        return false;
    }
};