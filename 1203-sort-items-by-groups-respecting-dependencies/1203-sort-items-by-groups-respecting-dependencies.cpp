
class Solution {
public:
    vector<int> topo(vector<vector<int>>& adj, vector<int>& indegree, int n) {
        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> ans;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        if (ans.size() != n)
            return {};

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemAdj(n);
        vector<vector<int>> groupAdj(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {

                itemAdj[j].push_back(i);
                itemIndegree[i]++;

                if (group[i] != group[j]) {
                    groupAdj[group[j]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort of items
        vector<int> itemOrder = topo(itemAdj, itemIndegree, n);

        if (itemOrder.empty())
            return {};

        // Topological sort of groups
        vector<int> groupOrder = topo(groupAdj, groupIndegree, m);

        if (groupOrder.empty())
            return {};

        // Store items according to their groups
        vector<vector<int>> groupedItems(m);

        for (int x : itemOrder)
            groupedItems[group[x]].push_back(x);

        // Construct final answer
        vector<int> ans;

        for (int g : groupOrder) {
            for (int x : groupedItems[g])
                ans.push_back(x);
        }

        return ans;
    }
};
