cpp
#include <iostream>
#include <vector>
#include <queue>

using namespace std;

struct Edge {
    int u, v;
    char sign;
};

int main() {
    setlocale(LC_ALL, "Russian");
    int n = 5;
    vector<Edge> edges = {
        {1, 2, '+'}, {1, 3, '-'}, {2, 3, '-'},
        {2, 4, '+'}, {3, 4, '-'}, {4, 5, '-'}, {1, 5, '-'}
    };

    vector<vector<pair<int, int>>> adj(n + 1);
    for (auto e : edges) {
        int w = (e.sign == '+') ? 1 : -1;
        adj[e.u].push_back({e.v, w});
        adj[e.v].push_back({e.u, w});
    }

    vector<int> coalition(n + 1, 0);
    bool isBalanced = true;

    for (int start = 1; start <= n; ++start) {
        if (coalition[start] != 0) continue;
        coalition[start] = 1;
        queue<int> q;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (auto edge : adj[u]) {
                int v = edge.first;
                int sign = edge.second;
                int expected = coalition[u] * sign;

                if (coalition[v] == 0) {
                    coalition[v] = expected;
                    q.push(v);
                } else if (coalition[v] != expected) {
                    isBalanced = false;
                }
            }
        }
    }

    if (isBalanced) {
        cout << "Знаковый граф является структурно сбалансированным.\n";
        cout << "Коалиция 1: { ";
        for (int i = 1; i <= n; ++i) if (coalition[i] == 1) cout << i << " ";
        cout << "}\nКоалиция 2: { ";
        for (int i = 1; i <= n; ++i) if (coalition[i] == -1) cout << i << " ";
        cout << "}\n";
    } else {
        cout << "Граф не является сбалансированным.\n";
    }

    return 0;
}
