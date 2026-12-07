cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>

using namespace std;

void analyzeNetwork(int n, const vector<vector<int>>& adj, const string& title) {
    int diameter = 0;
    double totalDist = 0;
    int pairs = 0;

    for (int s = 0; s < n; ++s) {
        vector<int> dist(n, -1);
        queue<int> q;
        dist[s] = 0;
        q.push(s);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }

        for (int t = 0; t < n; ++t) {
            if (s != t) {
                diameter = max(diameter, dist[t]);
                totalDist += dist[t];
                pairs++;
            }
        }
    }

    cout << title << ":\n";
    cout << "  Диаметр сети D = " << diameter << "\n";
    cout << "  Средняя длина кратчайшего пути L = " << fixed << setprecision(2) << (totalDist / pairs) << "\n\n";
}

int main() {
    setlocale(LC_ALL, "Russian");
    int n = 8;
    vector<vector<int>> adj(n);

    auto addEdge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };

    auto removeEdge = [&](int u, int v) {
        adj[u].erase(remove(adj[u].begin(), adj[u].end(), v), adj[u].end());
        adj[v].erase(remove(adj[v].begin(), adj[v].end(), u), adj[v].end());
    };

    // Исходное кольцо N = 8, k = 2
    for (int i = 0; i < n; ++i) {
        addEdge(i, (i + 1) % n);
    }

    analyzeNetwork(n, adj, "1. Исходное регулярное кольцо (N=8, k=2)");

    // Перенаправление (rewiring) двух рёбер: (0,1)->(0,4) и (2,3)->(2,6)
    removeEdge(0, 1);
    addEdge(0, 4);

    removeEdge(2, 3);
    addEdge(2, 6);

    analyzeNetwork(n, adj, "2. Сеть после перенаправления 2 рёбер ((0,4) и (2,6))");

    return 0;
}
