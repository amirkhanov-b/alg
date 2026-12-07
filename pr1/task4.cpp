cpp
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int n = 7;
    vector<pair<int, int>> edges = {
        {1,4}, {1,5}, {1,6}, {1,7}, {2,4}, {2,7},
        {3,4}, {3,5}, {3,6}, {3,7}, {4,7}
    };

    vector<vector<int>> adj(n + 1);
    for (auto e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
    }

    bool isEulerian = true;
    cout << "Степени вершин:\n";
    for (int i = 1; i <= n; ++i) {
        cout << "deg(" << i << ") = " << adj[i].size() << "\n";
        if (adj[i].size() % 2 != 0) isEulerian = false;
    }

    if (isEulerian) {
        cout << "\nГраф является эйлеровым (достраивать не требуется).\n";
    }

    stack<int> st;
    vector<int> cycle;
    st.push(1);

    while (!st.empty()) {
        int u = st.top();
        if (!adj[u].empty()) {
            int v = adj[u].back();
            adj[u].pop_back();
            auto it = find(adj[v].begin(), adj[v].end(), u);
            if (it != adj[v].end()) adj[v].erase(it);
            st.push(v);
        } else {
            cycle.push_back(u);
            st.pop();
        }
    }

    reverse(cycle.begin(), cycle.end());
    cout << "Эйлеров цикл: ";
    for (size_t i = 0; i < cycle.size(); ++i) {
        cout << cycle[i] << (i + 1 < cycle.size() ? " -> " : "");
    }
    cout << "\n";

    return 0;
}
