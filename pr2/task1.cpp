cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int INF = 1e9;

int main() {
    setlocale(LC_ALL, "Russian");
    int n = 6;
    vector<vector<pair<int, int>>> adj(n + 1);

    // Ориентированные рёбра (u, v, вес)
    adj[1].push_back({2, 1});
    adj[1].push_back({4, 7});
    adj[2].push_back({3, 4});
    adj[3].push_back({1, 2});
    adj[3].push_back({4, 13});
    adj[4].push_back({5, 1});
    adj[5].push_back({3, 12});
    adj[5].push_back({6, 5});
    adj[6].push_back({3, 2});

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
