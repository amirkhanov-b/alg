cpp
#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int n = 5;
    vector<pair<int, int>> edges = {
        {1, 2}, {2, 3}, {2, 4}, {3, 5}, {4, 5}, {5, 1}
    };
    int m = edges.size();

    vector<vector<int>> adjMatrix(n, vector<int>(n, 0));
    vector<vector<int>> incMatrix(n, vector<int>(m, 0));
    vector<vector<int>> adjList(n);

    for (int j = 0; j < m; ++j) {
        int u = edges[j].first - 1;
        int v = edges[j].second - 1;
        adjMatrix[u][v] = 1;
        incMatrix[u][j] = -1;
        incMatrix[v][j] = 1;
        adjList[u].push_back(v + 1);
    }

    cout << "Матрица смежности:\n";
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
        cout << i + 1 << ": ";
        for (size_t k = 0; k < adjList[i].size(); ++k) {
            cout << adjList[i][k] << (k + 1 < adjList[i].size() ? ", " : "");
        }
        cout << "\n";
    }

    return 0;
}
