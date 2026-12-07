cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int INF = 1e9;

void addUndirectedEdge(vector<vector<pair<int, int>>>& adj, int u, int v, int w) {
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
}

int main() {
    setlocale(LC_ALL, "Russian");
    int n = 6;
    vector<vector<pair<int, int>>> adj(n + 1);

    addUndirectedEdge(adj, 1, 2, 3);
    addUndirectedEdge(adj, 1, 4, 7);
    addUndirectedEdge(adj, 1, 5, 8);
    addUndirectedEdge(adj, 2, 3, 1);
    addUndirectedEdge(adj, 2, 4, 4);
    addUndirectedEdge(adj, 3, 4, 2);
    addUndirectedEdge(adj, 3, 6, 3);
    addUndirectedEdge(adj, 4, 5, 3);
    addUndirectedEdge(adj, 4, 6, 4);
    addUndirectedEdge(adj, 5, 6, 9);

    int start = 1, target = 6;
    vector<int> dist(n + 1, INF);
    vector<int> parent(n + 1, -1);
    dist[start] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (auto edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    cout << "Кратчайшее расстояние от " << start << " до " << target << ": " << dist[target] << "\n";

    vector<int> path;
    for (int v = target; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());

    cout << "Путь: ";
    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i] << (i + 1 < path.size() ? " -> " : "");
    }
    cout << "\n";

    return 0;
}
