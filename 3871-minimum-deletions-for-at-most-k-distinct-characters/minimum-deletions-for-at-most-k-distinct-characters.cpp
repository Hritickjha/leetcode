class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map<char, int> freq;

        for (char c : s) {
            freq[c]++;
        }

        if (freq.size() <= k) {
            return 0;
        }

        vector<int> frequencies;

        for (auto it : freq) {
            frequencies.push_back(it.second);
        }

        sort(frequencies.begin(), frequencies.end());

        int deletions = 0;
        int distinct = frequencies.size();

        for (int i = 0; distinct > k; i++) {
            deletions += frequencies[i];
            distinct--;
        }

        return deletions;
    }
};