class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        vector<int> left(n + 1, m + 1);
        vector<int> right(n + 1, -1);

        int j = 0;
        left[0] = 0;

        for (int i = 0; i < n; i++) {
            if (left[i] > m) continue;

            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j < m) {
                left[i + 1] = j + 1;
                j++;
            }
        }

        if (left[n] <= m) return true;

        right[n] = m;
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j >= 0) {
                right[i] = j;
                j--;
            }
        }

        for (int i = 0; i < n; i++) {
            if (left[i] < right[i + 1]) {
                return true;
            }
        }

        return false;
    }
};