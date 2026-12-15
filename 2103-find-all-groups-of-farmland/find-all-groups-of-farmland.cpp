class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        vector<vector<int>> res;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 1) {
                    // (i, j) is the top-left corner of a new group
                    int r2 = i, c2 = j;

                    // extend down
                    while (r2 + 1 < m && land[r2 + 1][j] == 1) r2++;
                    // extend right
                    while (c2 + 1 < n && land[i][c2 + 1] == 1) c2++;

                    // mark the whole rectangle as visited
                    for (int r = i; r <= r2; r++)
                        for (int c = j; c <= c2; c++)
                            land[r][c] = 0;

                    res.push_back({i, j, r2, c2});
                }
            }
        }
        return res;
    }
};