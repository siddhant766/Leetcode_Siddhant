class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int g = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = g++;
            }
        }

        vector<vector<int>> itemAdj(n), groupAdj(g);
        vector<int> itemIndeg(n, 0), groupIndeg(g, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                itemAdj[prev].push_back(curr);
                itemIndeg[curr]++;

                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndeg[group[curr]]++;
                }
            }
        }

        auto topoSort = [](int nodes, const vector<vector<int>>& adj, vector<int>& indeg) {
            queue<int> q;
            for (int i = 0; i < nodes; ++i) {
                if (indeg[i] == 0) q.push(i);
            }
            vector<int> order;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);
                for (int v : adj[u]) {
                    if (--indeg[v] == 0) {
                        q.push(v);
                    }
                }
            }
            return order.size() == nodes ? order : vector<int>{};
        };

        vector<int> itemOrder = topoSort(n, itemAdj, itemIndeg);
        vector<int> groupOrder = topoSort(g, groupAdj, groupIndeg);

        if (itemOrder.empty() || groupOrder.empty()) return {};

        vector<vector<int>> groupedItems(g);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int grp : groupOrder) {
            for (int item : groupedItems[grp]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};