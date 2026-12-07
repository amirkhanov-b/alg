cpp
#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& order) {
    visited[u] = true;
    order.push_back(u);
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v, adj, visited, order);
        }
    }
}

vector<int> bfs(int start, int n, const vector<vector<int>>& adj) {
    vector<bool> visited(n + 1, false);
    queue<int> q;
    vector<int> order;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    return order;
}

int main() {
    setlocale(LC_ALL, "Russian");
    int n = 10;
    vector<vector<int>> adj(n + 1);

    auto addEdge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };

    addEdge(1, 2); addEdge(1, 3);
    addEdge(2, 4); addEdge(2, 5);
    addEdge(3, 6); addEdge(3, 7);
    addEdge(4, 8); addEdge(5, 8);
    addEdge(6, 9); addEdge(7, 9);
    addEdge(8, 10); addEdge(9, 10);

    vector<bool> visited(n + 1, false);
    vector<int> dfsOrder;
    dfs(1, adj, visited, dfsOrder);

    cout << "DFS от вершины 1 (посещено " << dfsOrder.size() << "): ";
    for (int v : dfsOrder) cout << v << " ";
    cout << "\n";

    vector<int> bfsOrder = bfs(1, n, adj);
    cout << "BFS от вершины 1 (посещено " << bfsOrder.size() << "): ";
    for (int v : bfsOrder) cout << v << " ";
    cout << "\n";

    return 0;
}
