#include <iostream>
#include <climits>
using namespace std;

const int INF = INT_MAX / 2;
const int N = 8;

void floydWarshall(int dist[N][N]) {
    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                if (dist[i][k] < INF && dist[k][j] < INF)
                    if (dist[i][k] + dist[k][j] < dist[i][j])
                        dist[i][j] = dist[i][k] + dist[k][j];
}

void printMatrix(int dist[N][N]) {
    cout << "\nМатрица кратчайших расстояний:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (dist[i][j] == INF) cout << "inf\t";
            else                   cout << dist[i][j] << "\t";
        }
        cout << "\n";
    }
}

int main() {
    int dist[N][N];

    // Инициализация: 0 на диагонали, INF везде остальном
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            dist[i][j] = (i == j) ? 0 : INF;

    // Рёбра графа (from, to, weight) — есть отрицательные веса
    dist[0][1] = 4;
    dist[0][2] = 2;
    dist[1][3] = 5;
    dist[1][4] = -1;  // отрицательный
    dist[2][1] = -3;  // отрицательный
    dist[2][3] = 8;
    dist[3][5] = 2;
    dist[4][5] = 3;
    dist[4][6] = -2;  // отрицательный
    dist[5][7] = 1;
    dist[6][7] = 4;
    dist[7][3] = 6;

    printMatrix(dist);
    floydWarshall(dist);
    printMatrix(dist);

    // Проверка отрицательных циклов
    bool ok = true;
    for (int i = 0; i < N; i++)
        if (dist[i][i] < 0) { ok = false; break; }
    cout << (ok ? "Отрицательных циклов нет\n" : "Есть отрицательный цикл!\n");

    return 0;
}