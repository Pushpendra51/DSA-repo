
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> d(n - 1), l(n - 1, 1), r(n - 1, 1);

        for (int i = 0; i < n - 1; i++)
            d[i] = nums[i + 1] - nums[i];

        int ans = 3;

        for (int i = 1; i < n - 1; i++)
            if (d[i] == d[i - 1])
                l[i] = l[i - 1] + 1;

        for (int i = n - 3; i >= 0; i--)
            if (d[i] == d[i + 1])
                r[i] = r[i + 1] + 1;

        for (int i = 0; i < n - 1; i++)
            ans = max(ans, l[i] + 2);

        for (int i = 0; i < n - 2; i++) {
            int sum = d[i] + d[i + 1];

            if (sum % 2 == 0) {
                int diff = sum / 2;
                int left = 0, right = 0;

                if (i > 0 && d[i - 1] == diff)
                    left = l[i - 1];

                if (i + 2 < n - 1 && d[i + 2] == diff)
                    right = r[i + 2];

                ans = max(ans, left + right + 3);
            }
        }

        return min(ans, n);
    }
};
