class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // Mark the range covered by each working bulb
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);
                diff[left]++;
                diff[right + 1]--;
            }
        }

        // Prefix sum tells us whether each position is lit
        vector<bool> lit(n, false);
        int active = 0;
        for (int i = 0; i < n; i++) {
            active += diff[i];
            lit[i] = active > 0;
        }

        // Greedy: cover the leftmost dark position
        int count = 0;
        int i = 0;
        while (i < n) {
            if (lit[i]) {
                i++;
            } else {
                count++;
                i += 3;
            }
        }

        return count;
    }
};