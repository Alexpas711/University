#include <iostream>
#include <vector>
using namespace std;

const int N = 7;
vector<int> adj[N];
bool visited[N];

int dfs(int v) {
    visited[v] = true;
    int size = 1;
    for (int u : adj[v])
        if (!visited[u])
            size += dfs(u);
    return size;
}

int main() {
    // Компоненты: {0,1,2,3}, {4,5}, {6}
    adj[0].push_back(1); adj[1].push_back(0);
    adj[1].push_back(2); adj[2].push_back(1);
    adj[2].push_back(3); adj[3].push_back(2);
    adj[4].push_back(5); adj[5].push_back(4);

    int maxSize = 0;
    int maxStart = 0;
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            int s = dfs(i);
            if (s > maxSize) { maxSize = s; maxStart = i; }
        }
    }
    cout << "Самая крупная компонента содержит " << maxSize << " вершин\n";
    return 0;
}