class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        const int INF = INT_MAX / 2;

        // pre[i]: number of chars of t consumed to match s[0..i-1] greedily
        vector<int> pre(n + 1, INF);
        pre[0] = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) j++;
            if (j == m) break;
            j++;
            pre[i + 1] = j;
        }

        // already a subsequence, no replacement needed
        if (pre[n] <= m) return true;

        // suf[i]: largest start index p in t such that s[i..n-1] is a subsequence of t[p..]
        vector<int> suf(n + 2, -1);
        suf[n] = m;
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j < 0) break;
            suf[i] = j;
            j--;
        }

        // try replacing each index i
        for (int i = 0; i < n; i++) {
            if (pre[i] >= INF) break;          // prefix cannot be matched
            if (suf[i + 1] < 0) continue;      // suffix cannot be matched
            if (pre[i] < suf[i + 1]) return true;
        }
        return false;
    }
};