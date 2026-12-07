cpp
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

vector<string> names = {"A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L"};

void dfsComp(int u, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& comp) {
    visited[u] = true;
    comp.push_back(u);
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfsComp(v, adj, visited, comp);
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    int n = names.size();
    vector<vector<int>> adj(n);

    auto addEdge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };

    // 0:A, 1:B, 2:C, 3:D | 4:E, 5:F, 6:G | 7:H | 8:I, 9:J, 10:K, 11:L
    addEdge(0, 1); addEdge(1, 2); addEdge(0, 2); addEdge(2, 3); // Компонента 1
    addEdge(4, 5); addEdge(5, 6);                               // Компонента 2
    addEdge(8, 9); addEdge(9, 10); addEdge(10, 11); addEdge(11, 8); // Компонента 4

    vector<bool> visited(n, false);
    int compNum = 1;

    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            vector<int> comp;
            dfsComp(i, adj, visited, comp);
            sort(comp.begin(), comp.end());

            cout << "Компонента " << compNum++ << ": { ";
            for (int v : comp) cout << names[v] << " ";
            cout << "}\n";

            // Проверка двудольности через BFS
            vector<int> color(n, -1);
            queue<int> q;
            color[comp[0]] = 0;
            q.push(comp[0]);
            bool isBipartite = true;

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : adj[u]) {
                    if (color[v] == -1) {
                        color[v] = 1 - color[u];
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        isBipartite = false;
                    }
                }
            }

            if (isBipartite) {
                cout << "  -> Двудольная: Да. Доля 0: { ";
                for (int v : comp) if (color[v] == 0) cout << names[v] << " ";
                cout << "}, Доля 1: { ";
                for (int v : comp) if (color[v] == 1) cout << names[v] << " ";
                cout << "}\n\n";
            } else {
                cout << "  -> Двудольная: Нет (содержит нечётный цикл / треугольник A-B-C).\n\n";
            }
        }
    }

    return 0;
}
