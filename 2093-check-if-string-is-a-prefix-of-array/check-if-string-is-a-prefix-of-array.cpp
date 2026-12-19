class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i = 0; // current position in s
        int n = s.size();

        for (const string& w : words) {
            // If adding this word would overshoot s, or it doesn't match, fail
            if (i + w.size() > n || s.compare(i, w.size(), w) != 0) {
                return false;
            }
            i += w.size();
            if (i == n) return true; // s fully matched by the first k words
        }
        return false; // ran out of words before covering all of s
    }
};