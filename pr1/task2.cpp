cpp
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct Edge {
    int u, v, w;
};

int main() {
    setlocale(LC_ALL, "Russian");
    vector<string> names = {"W", "X", "Y", "Z"};
    int n = names.size();

    // Индексы: 0-W, 1-X, 2-Y, 3-Z
    vector<Edge> edges = {
        {0, 2, 3}, {0, 3, 5}, {1, 2, 2}, {1, 3, 4}, {2, 3, 1}
    };
    int m = edges.size();

    vector<vector<int>> adjMatrix(n, vector<int>(n, 0));
    vector<vector<int>> incMatrix(n, vector<int>(m, 0));
    vector<vector<pair<string, int>>> adjList(n);

    for (int j = 0; j < m; ++j) {
        int u = edges[j].u;
        int v = edges[j].v;
        int w = edges[j].w;

        adjMatrix[u][v] = w;
        adjMatrix[v][u] = w;

        incMatrix[u][j] = 1;
        incMatrix[v][j] = 1;

        adjList[u].push_back({names[v], w});
        adjList[v].push_back({names[u], w});
    }

    cout << "Матрица смежности (W, X, Y, Z):\n";
    for (const auto& row : adjMatrix) {
        for (int val : row) cout << setw(3) << val;
        cout << "\n";
    }

    cout << "\nМатрица инцидентности:\n";
    for (const auto& row : incMatrix) {
        for (int val : row) cout << setw(3) << val;
        cout << "\n";
    }

    cout << "\nСписки смежности:\n";
    for (int i = 0; i < n; ++i) {
        cout << names[i] << ": ";
        for (size_t k = 0; k < adjList[i].size(); ++k) {
            cout << adjList[i][k].first << "(" << adjList[i][k].second << ")"
                 << (k + 1 < adjList[i].size() ? ", " : "");
        }
        cout << "\n";
    }

    return 0;
}
