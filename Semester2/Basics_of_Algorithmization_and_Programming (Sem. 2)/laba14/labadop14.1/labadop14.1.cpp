#include <iostream>
#include <vector>
using namespace std;

const int N = 7;
vector<int> adj[N];
bool visited[N];
vector<int> component;

void dfs(int v) {
    visited[v] = true;
    component.push_back(v);
    for (int u : adj[v])
        if (!visited[u])
            dfs(u);
}

int main() {
    // Граф с тремя компонентами: {0,1,2}, {3,4}, {5,6}
    adj[0].push_back(1); adj[1].push_back(0);
    adj[1].push_back(2); adj[2].push_back(1);
    adj[3].push_back(4); adj[4].push_back(3);
    adj[5].push_back(6); adj[6].push_back(5);

    int count = 0;
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            component.clear();
            dfs(i);
            count++;
            cout << "Компонента " << count << ": ";
            for (int v : component) cout << v << " ";
            cout << "\n";
        }
    }
    cout << "Всего компонент: " << count << "\n";
    return 0;
}