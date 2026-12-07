cpp
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

const int INF = 1e9;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<string> names = {"S", "A", "B", "C", "T"};
    int n = names.size();
    vector<vector<pair<int, int>>> adj(n);

    // Индексы: 0-S, 1-A, 2-B, 3-C, 4-T
    adj[0].push_back({1, 5});  // S -> A (5)
    adj[0].push_back({2, 10}); // S -> B (10)
    adj[1].push_back({3, 3});  // A -> C (3)
    adj[1].push_back({4, 12}); // A -> T (12)
    adj[2].push_back({3, 2});  // B -> C (2)
    adj[3].push_back({4, 4});  // C -> T (4)

    int start = 0, target = 4;
    vector<int> dist(n, INF);
    vector<int> parent(n, -1);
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

    cout << "Минимальное время доставки от " << names[start] << " до " << names[target]
         << ": " << dist[target] << " мин.\n";

    vector<int> path;
    for (int v = target; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());

    cout << "Оптимальный маршрут: ";
    for (size_t i = 0; i < path.size(); ++i) {
        cout << names[path[i]] << (i + 1 < path.size() ? " -> " : "");
    }
    cout << "\n";

    return 0;
}
