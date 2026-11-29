class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    int findParent(int x) {
        if (x == parent[x])
            return x;

        return parent[x] = findParent(parent[x]);
    }
    void Union(int x, int y) {
        int x_parent = findParent(x);
        int y_parent = findParent(y);

        if (x_parent == y_parent)
            return;
        if (rank[x_parent] > rank[y_parent]) {
            parent[y_parent] = x_parent;
        } else if (rank[x_parent] < rank[y_parent]) {
            parent[x_parent] = y_parent;
        } else {
            parent[x_parent] = y_parent;
            rank[y_parent]++;
        }
    }
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        rank.assign(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
        vector<bool> result;

        for (auto& request : requests) {
            int u = request[0];
            int v = request[1];

            int rootU = findParent(u);
            int rootV = findParent(v);

            bool canBeFriends = true;

            // if they are in different group
            if (rootU != rootV) {
                for (auto& res : restrictions) {
                    int rootX = findParent(res[0]);
                    int rootY = findParent(res[1]);

                    if ((rootX == rootU && rootY == rootV) ||
                        (rootX == rootV && rootY == rootU)) {
                        canBeFriends = false;
                        break;
                    }
                }
            }
            if (canBeFriends) {
                Union(u, v);
            }
            result.push_back(canBeFriends);
        }
        return result;
    }
};