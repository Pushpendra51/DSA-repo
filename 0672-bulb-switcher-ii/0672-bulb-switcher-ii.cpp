class Solution {
public:
    int flipLights(int n, int presses) {
        n = min(n, 3);
        set<string> s;

        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);

            if (cnt > presses || (presses - cnt) % 2)
                continue;

            string state(n, '1');

            for (int i = 0; i < n; i++) {
                int b = i + 1;

                if (mask & 1) state[i] ^= 1;
                if ((mask & 2) && b % 2 == 0) state[i] ^= 1;
                if ((mask & 4) && b % 2 == 1) state[i] ^= 1;
                if ((mask & 8) && b % 3 == 1) state[i] ^= 1;
            }

            s.insert(state);
        }

        return s.size();
    }
};