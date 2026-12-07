cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    vector<string> names = {"A", "B", "C", "D", "E", "F"};
    int n = names.size();
    vector<vector<bool>> adj(n, vector<bool>(n, false));

    auto addEdge = [&](int u, int v) {
        adj[u][v] = adj[v][u] = true;
    };

    // 0:A, 1:B, 2:C, 3:D, 4:E, 5:F
    addEdge(0, 1); addEdge(0, 2); addEdge(0, 3);
    addEdge(1, 3); addEdge(1, 4);
    addEdge(2, 3); addEdge(2, 4);
    addEdge(3, 4);
    addEdge(4, 5);

    vector<int> order = {0, 1, 2, 3, 4, 5};
    vector<int> deg(n, 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (adj[i][j]) deg[i]++;

    sort(order.begin(), order.end(), [&](int a, int b) {
        if (deg[a] != deg[b]) return deg[a] > deg[b];
        return a < b;
    });

    cout << "Вершины по убыванию степеней:\n";
    for (int u : order) cout << names[u] << "(deg=" << deg[u] << ") ";
    cout << "\n\n";

    vector<int> color(n, 0);
    int currentColor = 0;

    for (int i = 0; i < n; ++i) {
        int u = order[i];
        if (color[u] != 0) continue;

        currentColor++;
        color[u] = currentColor;
        vector<int> bucket = {u};

        for (int j = i + 1; j < n; ++j) {
            int v = order[j];
            if (color[v] == 0) {
                bool canColor = true;
                for (int member : bucket) {
                    if (adj[v][member]) {
                        canColor = false;
                        break;
                    }
                }
                if (canColor) {
                    color[v] = currentColor;
                    bucket.push_back(v);
                }
            }
        }

        cout << "Цвет " << currentColor << " (букет): { ";
        for (size_t k = 0; k < bucket.size(); ++k) {
            cout << names[bucket[k]] << (k + 1 < bucket.size() ? ", " : " ");
        }
        cout << "}\n";
    }

    cout << "\nХроматическое число графа X(G) = " << currentColor << "\n";

    return 0;
}
