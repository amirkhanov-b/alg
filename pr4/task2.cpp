cpp
#include <iostream>
#include <vector>
#include <string>
#include <set>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<string> names = {"A", "B", "C", "D", "E", "F"};
    int n = names.size();
    vector<set<int>> adj(n);

    auto addEdge = [&](int u, int v) {
        adj[u].insert(v);
        adj[v].insert(u);
    };

    // 0:A, 1:B, 2:C, 3:D, 4:E, 5:F
    addEdge(0, 1); addEdge(0, 2); addEdge(0, 3);
    addEdge(1, 3); addEdge(1, 4);
    addEdge(2, 3); addEdge(2, 4);
    addEdge(3, 4);
    addEdge(4, 5);

    vector<bool> removed(n, false);
    vector<string> indepSet;
    int step = 1;

    while (true) {
        int minDeg = 1e9, bestV = -1;
        cout << "Шаг " << step << ". Текущие степени: ";
        for (int i = 0; i < n; ++i) {
            if (!removed[i]) {
                cout << names[i] << "(" << adj[i].size() << ") ";
                if ((int)adj[i].size() < minDeg) {
                    minDeg = adj[i].size();
                    bestV = i;
                }
            }
        }
        if (bestV == -1) {
            cout << "граф пуст.\n";
            break;
        }
        cout << "\n  -> Выбираем вершину " << names[bestV] << " (deg = " << minDeg << ")\n";
        indepSet.push_back(names[bestV]);

        vector<int> toRemove;
        toRemove.push_back(bestV);
        for (int neighbor : adj[bestV]) {
            toRemove.push_back(neighbor);
        }

        for (int u : toRemove) {
            if (!removed[u]) {
                removed[u] = true;
                for (int v : adj[u]) {
                    adj[v].erase(u);
                }
                adj[u].clear();
            }
        }
        step++;
    }

    cout << "\nМаксимальное независимое множество: { ";
    for (size_t i = 0; i < indepSet.size(); ++i) {
        cout << indepSet[i] << (i + 1 < indepSet.size() ? ", " : " ");
    }
    cout << "}\n";

    return 0;
}
