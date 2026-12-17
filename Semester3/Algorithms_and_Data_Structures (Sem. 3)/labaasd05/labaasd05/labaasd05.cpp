#include <iostream>
#include <climits>
using namespace std;

const int N = 8, E = 16;

int matrix[N][N] = {
    {INT_MAX,       2, INT_MAX,       8,       2, INT_MAX, INT_MAX, INT_MAX},
    {      2, INT_MAX,       3,      10,       5, INT_MAX, INT_MAX, INT_MAX},
    {INT_MAX,       3, INT_MAX, INT_MAX,      12, INT_MAX, INT_MAX,       7},
    {      8,      10, INT_MAX, INT_MAX,      14,       3,       1, INT_MAX},
    {      2,       5,      12,      14, INT_MAX,      11,       4,       8},
    {INT_MAX, INT_MAX, INT_MAX,       3,      11, INT_MAX,       6, INT_MAX},
    {INT_MAX, INT_MAX, INT_MAX,       1,       4,       6, INT_MAX,       9},
    {INT_MAX, INT_MAX,       7, INT_MAX,       8, INT_MAX,       9, INT_MAX}
};

void Prima(int start) {
    int number = 0;
    int longer = 0;
    bool visit[N] = { false };
    visit[start] = true;
    while (number < N - 1) {
       int min = INT_MAX;
       int posI = 0;
       int posJ = 0;
        for (int i = 0; i < N; i++) {
            if (visit[i]) {
                for (int j = 0; j < N; j++) {
                    if (!visit[j] && matrix[i][j] < min) {                       
                            min = matrix[i][j];
                            posI = i;
                            posJ = j;
                    }
                }
            }
        }
        cout << posI + 1 << " - " << posJ + 1 << "\t" << min << "\n";
        number++;
        visit[posJ] = true;
        longer += min;
    }
    cout << "Вес: " << longer << "\n";
}

struct Edge {
    int a, b, wt;
};

void Kraskala() {
    Edge e[E] = {
        { 1, 2, 2 },{ 2, 3, 3 },{ 1, 4, 8 },{ 1, 5, 2 },{ 2, 4, 10 },
        { 2, 5, 5 },{ 3, 5, 12 },{ 3, 8, 7 },{ 4, 5, 14 },{ 4, 6, 3 },
        { 4, 7, 1 },{ 5, 6, 11 },{ 5, 7, 4 },{ 5, 8, 8 },{ 6, 7, 6 },
        { 7, 8, 9 }
    };

    for (int i = 0; i < E - 1; i++)
        for (int j = 0; j < E - 1 - i; j++)
            if (e[j].wt > e[j + 1].wt) {
                Edge t = e[j]; e[j] = e[j + 1]; e[j + 1] = t;
            }

    int comp[N + 1];
    for (int i = 1; i <= N; i++) comp[i] = i;

    int total = 0, count = 0;

    for (int i = 0; i < E && count < N - 1; i++) {
        int ca = comp[e[i].a];
        int cb = comp[e[i].b];
        if (ca == cb) continue;

        for (int v = 1; v <= N; v++) {
            if (comp[v] == cb) comp[v] = ca;
        }
        total += e[i].wt;
        count++;
        cout << e[i].a << " - " << e[i].b << "\t" << e[i].wt << endl;
    }

    cout << "Вес: " << total << endl;
}
int main() {
    setlocale(LC_CTYPE, "Rus");
    int start;
    cout << "Введите стартовую вершину: ";
    cin >> start;
    if (start < 1 || start > N) {
        cout << "Ошибка ввода";
        return 1;
    }
    Prima(start - 1);
    cout << "\n";
    Kraskala();
    cout << "Цикломатическое число: " << E - N + 1 << "\n";
}