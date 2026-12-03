
class Solution {
public:
    vector<int> topologicalSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        vector<int> result;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            result.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;
                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (result.size() != adj.size()) {
            return {};
        }

        return result;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        // Assign a unique group to every ungrouped item
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        int totalGroups = m;

        // Graphs for items and groups
        vector<vector<int>> itemAdj(n);
        vector<vector<int>> groupAdj(totalGroups);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(totalGroups, 0);

        // Build dependency graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemAdj[prev].push_back(i);
                itemIndegree[i]++;

                // Add an edge between groups only if they differ
                if (group[prev] != group[i]) {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topologically sort items and groups
        vector<int> sortedItems = topologicalSort(itemAdj, itemIndegree);
        vector<int> sortedGroups = topologicalSort(groupAdj, groupIndegree);

        if (sortedItems.empty() || sortedGroups.empty()) {
            return {};
        }

        // Group items according to their topological order
        vector<vector<int>> groupedItems(totalGroups);

        for (int item : sortedItems) {
            groupedItems[group[item]].push_back(item);
        }

        // Combine items following the group order
        vector<int> result;

        for (int g : sortedGroups) {
            for (int item : groupedItems[g]) {
                result.push_back(item);
            }
        }

        return result;
    }
};
