cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e9;
int n = 6;
vector<vector<int>> cap(7, vector<int>(7, 0));
vector<vector<int>> origCap(7, vector<int>(7, 0));
vector<bool> visited(7, false);

int dfs(int u, int t, int flow) {
    if (u == t) return flow;
    visited[u] = true;
    for (int v = 1; v <= n; ++v) {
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
    addEdge(1, 2, 3);
    addEdge(1, 4, 5);
    addEdge(2, 3, 5);
    addEdge(3, 5, 6);
    addEdge(3, 6, 5);
    addEdge(4, 2, 4);
    addEdge(4, 5, 2);
    addEdge(5, 6, 7);

    int s = 1, t = 6, maxFlow = 0;
    while (true) {
        fill(visited.begin(), visited.end(), false);
        int pushed = dfs(s, t, INF);
        if (pushed == 0) break;
        maxFlow += pushed;
    }

    cout << "Максимальный поток из 1 в 6: " << maxFlow << "\n";

    fill(visited.begin(), visited.end(), false);
    dfs(s, -1, INF);
    cout << "Рёбра минимального разреза:\n";
    for (int u = 1; u <= n; ++u) {
        for (int v = 1; v <= n; ++v) {
            if (visited[u] && !visited[v] && origCap[u][v] > 0) {
                cout << u << " -> " << v << " (ёмкость: " << origCap[u][v] << ")\n";
            }
        }
    }

    return 0;
}
