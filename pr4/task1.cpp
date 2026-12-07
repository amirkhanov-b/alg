cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>

using namespace std;

struct Edge {
    int u, v, w;
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

struct DSU {
    vector<int> parent;
    DSU(int n) : parent(n) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    bool unite(int i, int j) {
        int root_i = find(i), root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
            return true;
        }
        return false;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    vector<string> names = {"A", "B", "C", "D", "E", "F"};
    int n = names.size();
    vector<Edge> edges = {
        {0,1,4}, {0,2,7}, {0,3,3}, {1,2,5}, {1,3,2},
        {1,4,6}, {2,3,5}, {3,4,2}, {3,5,1}, {4,5,9}
    };

    // 1. Алгоритм Краскала
    vector<Edge> sortedEdges = edges;
    sort(sortedEdges.begin(), sortedEdges.end());
    DSU dsu(n);
    int kruskalWeight = 0;
    cout << "Алгоритм Краскала:\n";
    for (const auto& e : sortedEdges) {
        if (dsu.unite(e.u, e.v)) {
            cout << "  Ребро (" << names[e.u] << ", " << names[e.v] << ") вес " << e.w << "\n";
            kruskalWeight += e.w;
        }
    }
    cout << "Суммарный вес (Краскал): " << kruskalWeight << "\n\n";

    // 2. Алгоритм Прима (старт с A = 0)
    vector<vector<pair<int, int>>> adj(n);
    for (const auto& e : edges) {
        adj[e.u].push_back({e.v, e.w});
        adj[e.v].push_back({e.u, e.w});
    }

    vector<bool> inMST(n, false);
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<>> pq;
    inMST[0] = true;
    for (auto edge : adj[0]) pq.push({edge.second, {0, edge.first}});

    int primWeight = 0;
    cout << "Алгоритм Прима (старт с A):\n";
    while (!pq.empty()) {
        auto top = pq.top();
        pq.pop();
        int w = top.first;
        int u = top.second.first;
        int v = top.second.second;

        if (inMST[v]) continue;
        inMST[v] = true;
        primWeight += w;
        cout << "  Ребро (" << names[u] << ", " << names[v] << ") вес " << w << "\n";

        for (auto edge : adj[v]) {
            if (!inMST[edge.first]) {
                pq.push({edge.second, {v, edge.first}});
            }
        }
    }
    cout << "Суммарный вес (Прим): " << primWeight << "\n";

    return 0;
}
