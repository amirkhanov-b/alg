cpp
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

vector<string> names = {"A", "B", "C", "D", "E", "F", "G", "H"};

void topoDfs(int u, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& result) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            topoDfs(v, adj, visited, result);
        }
    }
    result.push_back(u);
}

int main() {
    setlocale(LC_ALL, "Russian");
    int n = names.size();
    vector<vector<int>> adj(n);

    auto addEdge = [&](int u, int v) {
        adj[u].push_back(v);
    };

    // 0:A, 1:B, 2:C, 3:D, 4:E, 5:F, 6:G, 7:H
    addEdge(0, 1); addEdge(0, 2); // A -> B, C
    addEdge(1, 3); addEdge(1, 4); // B -> D, E
    addEdge(2, 4); addEdge(2, 5); // C -> E, F
    addEdge(3, 6);                // D -> G
    addEdge(4, 6); addEdge(4, 7); // E -> G, H
    addEdge(5, 6);                // F -> G
    addEdge(6, 7);                // G -> H

    // 1. Топологическая сортировка
    vector<bool> visited(n, false);
    vector<int> topoOrder;
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            topoDfs(i, adj, visited, topoOrder);
        }
    }
    reverse(topoOrder.begin(), topoOrder.end());

    cout << "Топологическая сортировка (DFS): ";
    for (size_t i = 0; i < topoOrder.size(); ++i) {
        cout << names[topoOrder[i]] << (i + 1 < topoOrder.size() ? " -> " : "");
    }
    cout << "\n";

    // 2. Кратчайший путь от A (0) до H (7) через BFS
    int start = 0, target = 7;
    vector<int> dist(n, -1);
    vector<int> parent(n, -1);
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                q.push(v);
            }
        }
    }

    vector<int> path;
    for (int v = target; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());

    cout << "Кратчайший путь от A до H (BFS): ";
    for (size_t i = 0; i < path.size(); ++i) {
        cout << names[path[i]] << (i + 1 < path.size() ? " -> " : "");
    }
    cout << " (длина: " << dist[target] << " ребра)\n";

    return 0;
}
