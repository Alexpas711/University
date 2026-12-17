#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

int main() {
    setlocale(LC_CTYPE, "Rus");
    srand(time(0));
    int N;
    cout << "Введите количество городов: ";
    cin >> N;
    double pheromone;
    cout << "Введите начальное значение феромонов: ";
    cin >> pheromone;
    double alpha;
    cout << "Введите альфа: ";
    cin >> alpha;

    double beta;
    cout << "Введите бета: ";
    cin >> beta;

    int iterates;
    cout << "Введите количетсво итераций: ";
    cin >> iterates;
    if (pheromone <= 0 || alpha < 0 || beta < 0 || iterates <= 0 || N < 3) {
        cout << "Ошибка ввода";
        return 0;
    }
    int** matrix = new int* [N];
    for (int i = 0; i < N; i++) {
        matrix[i] = new int[N];
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            if (i == j) {
                matrix[i][j] = 0;
            }
            else if (i < j) {
                matrix[i][j] = 1 + rand() % 50;
                matrix[j][i] = matrix[i][j];
            }
        }
    }
    cout << "Матрица расстояний: \n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
    double** pheromones = new double* [N];
    for (int i = 0; i < N; i++) {
        pheromones[i] = new double[N];
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            pheromones[i][j] = pheromone;
        }
    }
    int** routes = new int* [N];
    for (int i = 0; i < N; i++) {
        routes[i] = new int[N + 1];
    }
    double* lengths = new double[N];
    int* bestRoute = new int[N + 1];
    double bestlength = 1e18;
    double evaporation = 0.5;
    double size = 100;

    for (int iterate = 0; iterate < iterates; iterate++) {
        for (int ant = 0; ant < N; ant++) {
            bool* visited = new bool[N];
            for (int i = 0; i < N; i++) {
                visited[i] = false;
            }
            int current = ant;
            routes[ant][0] = current;
            visited[current] = true;
            for (int step = 1; step < N; step++) {
                double sum = 0;
                for (int j = 0; j < N; j++) {
                    if (!visited[j]) {
                        sum += pow(pheromones[current][j] * 1000, alpha) * pow(1.0 / matrix[current][j], beta);
                    }
                }
                double random = (double)rand() / RAND_MAX * sum;
                double currentsum = 0;
                int next = -1;
                for (int j = 0; j < N; j++) {
                    if (!visited[j]) {
                        double bestpoint = pow(pheromones[current][j] * 1000, alpha) * pow(1.0 / matrix[current][j], beta);
                        currentsum += bestpoint;
                        if (random <= currentsum) {
                            next = j;
                            break;
                        }
                    }
                }
                if (next == -1) {
                    for (int j = 0; j < N; j++) {
                        if (!visited[j]) {
                            next = j;
                            break;
                        }
                    }
                }
                routes[ant][step] = next;
                visited[next] = true;
                current = next;
            }
            routes[ant][N] = routes[ant][0];
            double length = 0;
            for (int i = 0; i < N; i++) {
                length += matrix[routes[ant][i]][routes[ant][i + 1]];
            }
            lengths[ant] = length;
            if (length < bestlength) {
                bestlength = length;
                for (int i = 0; i <= N; i++) {
                    bestRoute[i] = routes[ant][i];
                }
            }
            delete[] visited;
        }
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                pheromones[i][j] *= (1 - evaporation);
            }
        }
        for (int ant = 0; ant < N; ant++) {
            double add = size / lengths[ant];
            for (int i = 0; i < N; i++) {
                int a = routes[ant][i];
                int b = routes[ant][i + 1];
                pheromones[a][b] += add;
                pheromones[b][a] += add;
            }
        }
        cout << "\nИтерация: " << iterate + 1;
        cout << "\nЛучший маршрут: ";
        for (int i = 0; i <= N; i++) {
            cout << bestRoute[i] << " ";
        }
        cout << "\nДлина маршрута: " << bestlength << endl;
    }
    cout << "\nЛучший маршрут за все итерации: ";
    for (int i = 0; i <= N; i++) {
        cout << bestRoute[i] << " ";
    }
    cout << "\nЛучшая длина за все итерации: " << bestlength;
    for (int i = 0; i < N; i++) {
        delete[] matrix[i];
        delete[] pheromones[i];
        delete[] routes[i];
    }
    delete[] pheromones;
    delete[] routes;
    delete[] lengths;
    delete[] bestRoute;
    delete[] matrix;
    return 0;
}
