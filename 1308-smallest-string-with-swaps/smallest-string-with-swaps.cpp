class Solution {
    vector<int> parent, sz;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; // path compression (halving)
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);

        for (auto& p : pairs) unite(p[0], p[1]);

        // Group indices by root; indices are added in increasing order
        vector<vector<int>> groups(n);
        for (int i = 0; i < n; i++) groups[find(i)].push_back(i);

        string res = s;
        for (int r = 0; r < n; r++) {
            if (groups[r].empty()) continue;

            string chars;
            chars.reserve(groups[r].size());
            for (int idx : groups[r]) chars += s[idx];

            sort(chars.begin(), chars.end());

            for (int k = 0; k < (int)groups[r].size(); k++)
                res[groups[r][k]] = chars[k];
        }
        return res;
    }
};