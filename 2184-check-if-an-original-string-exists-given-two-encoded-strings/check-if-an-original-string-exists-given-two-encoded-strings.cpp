
class Solution {
public:
    int n, m;
    int dp[41][41][2001];

    bool dfs(string &s1, string &s2, int i, int j, int diff) {
        if (i == n && j == m) {
            return diff == 0;
        }

        int &res = dp[i][j][diff + 1000];
        if (res != -1) return res;

        res = 0;

        // Parse digits from s1
        if (i < n && isdigit(s1[i])) {
            int num = 0;
            for (int k = i; k < n && k < i + 3 &&
                 isdigit(s1[k]); k++) {
                num = num * 10 + (s1[k] - '0');
                if (dfs(s1, s2, k + 1, j, diff + num))
                    return res = 1;
            }
        }

        // Parse digits from s2
        if (j < m && isdigit(s2[j])) {
            int num = 0;
            for (int k = j; k < m && k < j + 3 &&
                 isdigit(s2[k]); k++) {
                num = num * 10 + (s2[k] - '0');
                if (dfs(s1, s2, i, k + 1, diff - num))
                    return res = 1;
            }
        }

        // If s1 has a letter, consume it as a wildcard
        if (i < n && isalpha(s1[i]) && diff < 0) {
            if (dfs(s1, s2, i + 1, j, diff + 1))
                return res = 1;
        }

        // If s2 has a letter, consume it as a wildcard
        if (j < m && isalpha(s2[j]) && diff > 0) {
            if (dfs(s1, s2, i, j + 1, diff - 1))
                return res = 1;
        }

        // If both have letters, they must match
        if (i < n && j < m &&
            isalpha(s1[i]) && isalpha(s2[j]) &&
            diff == 0 && s1[i] == s2[j]) {
            if (dfs(s1, s2, i + 1, j + 1, 0))
                return res = 1;
        }

        return res;
    }

    bool possiblyEquals(string s1, string s2) {
        n = s1.size();
        m = s2.size();

        memset(dp, -1, sizeof(dp));

        return dfs(s1, s2, 0, 0, 0);
    }
};
