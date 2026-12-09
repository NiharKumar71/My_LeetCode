class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[128][128] = {};

        for (auto& p : mappings) {
            can[(unsigned char)p[0]][(unsigned char)p[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; i++) {
            bool match = true;

            for (int j = 0; j < m; j++) {
                unsigned char a = sub[j];
                unsigned char b = s[i + j];

                if (a != b && !can[a][b]) {
                    match = false;
                    break;
                }
            }

            if (match) return true;
        }

        return false;
    }
};