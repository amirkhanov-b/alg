cpp
#include <iostream>
#include <vector>
#include <string>
#include <set>

using namespace std;

vector<string> names = {"A", "B", "C", "D", "E", "F"};
vector<vector<int>> adj(6);

void findPaths(int u, int target, vector<int>& path) {
    path.push_back(u);
    if (u == target) {
        int edgesCount = path.size() - 1;
        if (edgesCount >= 3) {
            set<int> uniqueVerts(path.begin(), path.end());
            bool hasRepeats = (uniqueVerts.size() != path.size());

            for (size_t i = 0; i < path.size(); ++i) {
                cout << names[path[i]] << (i + 1 < path.size() ? " -> " : "");
            }
            cout << " | Рёбер: " << edgesCount
                 << " | Повторы вершин: " << (hasRepeats ? "Да" : "Нет") << "\n";
        }
    } else {
        for (int v : adj[u]) {
            findPaths(v, target, path);
        }
    }
    path.pop_back();
}

int main() {
    setlocale(LC_ALL, "Russian");
    // 0:A, 1:B, 2:C, 3:D, 4:E, 5:F
    vector<pair<int, int>> edges = {
        {0,1}, {0,2}, {1,3}, {2,3}, {2,4}, {3,4}, {3,5}, {4,5}
    };
    for (auto e : edges) adj[e.first].push_back(e.second);

    cout << "Пути из A в F длиной >= 3 рёбер:\n";
    vector<int> path;
    findPaths(0, 5, path);

    return 0;
}
