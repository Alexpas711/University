#include <iostream>
#include <vector>
using namespace std;

const int N = 6;
vector<int> adj[N];
bool visited[N];
int tin[N], low[N], timer_val = 0;

void dfs(int v, int parent) {
    visited[v] = true;
    tin[v] = low[v] = timer_val++;
    for (int u : adj[v]) {
        if (u == parent) continue;
        if (visited[u]) {
            low[v] = min(low[v], tin[u]);
        }
        else {
            dfs(u, v);
            low[v] = min(low[v], low[u]);
            if (low[u] > tin[v])
                cout << "Мост: " << v << " - " << u << "\n";
        }
    }
}

int main() {
    // Граф: 0-1-2-3, с мостами 0-1 и 2-3, и циклом 1-2-4-1
    auto addEdge = [](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
        };
    addEdge(0, 1);
    addEdge(1, 2);
    addEdge(2, 4);
    addEdge(4, 1);
    addEdge(2, 3);
    addEdge(3, 5);

    cout << "Мосты в графе:\n";
    for (int i = 0; i < N; i++)
        if (!visited[i])
            dfs(i, -1);

    return 0;
}