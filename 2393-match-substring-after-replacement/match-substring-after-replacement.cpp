class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canReplace[128][128] = {};

        for (auto &m : mappings) {
            canReplace[m[0]][m[1]] = true;
        }

        for (int i = 0; i <= (int)s.size() - (int)sub.size(); i++) {
            bool match = true;

            for (int j = 0; j < sub.size(); j++) {
                if (s[i + j] != sub[j] &&
                    !canReplace[sub[j]][s[i + j]]) {
                    match = false;
                    break;
                }
            }

            if (match) return true;
        }

        return false;
    }
};