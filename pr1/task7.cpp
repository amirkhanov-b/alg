cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n = 7;
vector<vector<int>> adj(8);
vector<vector<int>> allSimplePaths;

void dfs(int u, int target, vector<bool>& visited, vector<int>& path) {
    visited[u] = true;
    path.push_back(u);

    if (u == target) {
        allSimplePaths.push_back(path);
    } else {
        for (int v : adj[u]) {
            if (!visited[v]) {
                dfs(v, target, visited, path);
            }
        }
    }

    path.pop_back();
    visited[u] = false;
}

int main() {
    setlocale(LC_ALL, "Russian");
    vector<pair<int, int>> edges = {
        {1,2}, {1,3}, {2,4}, {2,5}, {3,5}, {4,6}, {5,6}, {5,7}, {6,7}
    };

    for (auto e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
    }

    vector<bool> visited(n + 1, false);
    vector<int> path;
    dfs(1, 7, visited, path);

    cout << "Все простые маршруты (без повторяющихся вершин) из 1 в 7:\n";
    int minEdges = 1e9;

    for (size_t i = 0; i < allSimplePaths.size(); ++i) {
        int edgesCount = allSimplePaths[i].size() - 1;
        if (edgesCount < minEdges) minEdges = edgesCount;

        cout << i + 1 << ") ";
        for (size_t j = 0; j < allSimplePaths[i].size(); ++j) {
            cout << allSimplePaths[i][j] << (j + 1 < allSimplePaths[i].size() ? " -> " : "");
        }
        cout << " (рёбер: " << edgesCount << ", простой: Да)\n";
    }

    cout << "\nКратчайшие маршруты (длина " << minEdges << " ребра):\n";
    for (const auto& p : allSimplePaths) {
        if ((int)p.size() - 1 == minEdges) {
            for (size_t j = 0; j < p.size(); ++j) {
                cout << p[j] << (j + 1 < p.size() ? " -> " : "");
            }
            cout << "\n";
        }
    }

    return 0;
}
