cpp
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int n = 6;
    vector<pair<int, int>> edges = {
        {1,2}, {1,3}, {1,5}, {1,6}, {2,3}, {2,4},
        {2,6}, {3,4}, {3,5}, {4,5}, {4,6}, {5,6}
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

    if (!isEulerian) {
        cout << "Граф не является эйлеровым.\n";
        return 0;
    }

    cout << "\nВсе степени чётные -> граф является эйлеровым.\n";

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
