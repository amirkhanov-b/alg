cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

const int INF = 1e9;
vector<string> names = {"S", "A", "B", "C", "D", "E", "F", "T"};
int n = 8;
vector<vector<int>> cap(8, vector<int>(8, 0));
vector<vector<int>> origCap(8, vector<int>(8, 0));
vector<bool> visited(8, false);

int dfs(int u, int t, int flow) {
    if (u == t) return flow;
    visited[u] = true;
    for (int v = 0; v < n; ++v) {
        if (!visited[v] && cap[u][v] > 0) {
            int pushed = dfs(v, t, min(flow, cap[u][v]));
            if (pushed > 0) {
                cap[u][v] -= pushed;
                cap[v][u] += pushed;
                return pushed;
            }
        }
    }
    return 0;
}

void addEdge(int u, int v, int c) {
    cap[u][v] = c;
    origCap[u][v] = c;
}

int main() {
    setlocale(LC_ALL, "Russian");
    // 0:S, 1:A, 2:B, 3:C, 4:D, 5:E, 6:F, 7:T
    addEdge(0, 1, 12); // S -> A
    addEdge(0, 2, 7);  // S -> B
    addEdge(1, 3, 5);  // A -> C
    addEdge(2, 3, 3);  // B -> C
    addEdge(3, 5, 6);  // C -> E
    addEdge(3, 4, 10); // C -> D
    addEdge(4, 5, 5);  // D -> E
    addEdge(4, 6, 4);  // D -> F
    addEdge(5, 6, 5);  // E -> F
    addEdge(6, 7, 7);  // F -> T

    int s = 0, t = 7, maxFlow = 0;
    while (true) {
        fill(visited.begin(), visited.end(), false);
        int pushed = dfs(s, t, INF);
        if (pushed == 0) break;
        maxFlow += pushed;
    }

    cout << "Максимальный поток из S в T: " << maxFlow << "\n";

    fill(visited.begin(), visited.end(), false);
    dfs(s, -1, INF);
    cout << "Рёбра минимального разреза:\n";
    for (int u = 0; u < n; ++u) {
        for (int v = 0; v < n; ++v) {
            if (visited[u] && !visited[v] && origCap[u][v] > 0) {
                cout << names[u] << " -> " << names[v] << " (ёмкость: " << origCap[u][v] << ")\n";
            }
        }
    }

    return 0;
}
