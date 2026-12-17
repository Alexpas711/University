#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <ctime>
#include <cstdlib>
#include <clocale>
using namespace std;
const int INF = INT_MAX;
vector<vector<int>> cities = {
    {INF, 25, 40, 31, 27, 10, 5, 9},
    {5, INF, 17, 30, 25, 15, 20, 10},
    {19, 15, INF, 6, 1, 20, 30, 25},
    {9, 50, 24, INF, 6, 10, 5, 9},
    {22, 8, 7, 10, INF, 15, 20, 10},
    {10, 15, 20, 10, 15, INF, 17, 30},
    {5, 20, 30, 5, 20, 17, INF, 6},
    {9, 10, 25, 9, 10, 30, 6, INF}
};

struct Route {
    vector<int> path;
    long long length;
};

long long calculateLength(vector<int> path) {
    long long length = 0;

    for (int i = 0; i < path.size() - 1; i++) {
        int a = path[i];
        int b = path[i + 1];

        if (cities[a][b] == INF)
            return LLONG_MAX;

        length += cities[a][b];
    }

    return length;
}


Route createRoute() {
    Route route;

    for (int i = 0; i < cities.size(); i++)
        route.path.push_back(i);


    for (int i = 1; i < route.path.size(); i++) {
        int j = 1 + rand() % (route.path.size() - 1);
        swap(route.path[i], route.path[j]);
    }


    route.path.push_back(0);

    route.length = calculateLength(route.path);

    return route;
}

bool compare(Route a, Route b) {
    return a.length < b.length;
}

Route crossover(Route dad, Route mom) {
    Route child;

    int point = 1 + rand() % (cities.size() - 1);

    for (int i = 0; i < point; i++)
        child.path.push_back(dad.path[i]);


    for (int city : mom.path) {
        if (find(child.path.begin(), child.path.end(), city)
            == child.path.end()) {
            child.path.push_back(city);
        }
    }

    child.path.push_back(0);
    child.length = calculateLength(child.path);

    return child;
}


void mutation(Route& route, double chance) {
    if (rand() % 10000 / 100.0 < chance) {
        int a = 1 + rand() % (cities.size() - 1);
        int b = 1 + rand() % (cities.size() - 1);

        while (a == b)
            b = 1 + rand() % (cities.size() - 1);

        swap(route.path[a], route.path[b]);

        route.length = calculateLength(route.path);
    }
}


void printRoute(Route route) {
    if (route.length == LLONG_MAX) {
        cout << "Допустимый маршрут не найден\n";
        return;
    }

    for (int city : route.path)
        cout << city + 1 << " ";

    cout << "\nДлина маршрута: " << route.length << endl;
}


void printMatrix() {
    for (auto row : cities) {
        for (int value : row) {
            if (value == INF)
                cout << "INF\t";
            else
                cout << value << "\t";
        }
        cout << endl;
    }
}


void addCity() {
    int n = cities.size();
    vector<int> newRow;

    int distance;

    for (int i = 0; i < n; i++) {
        cout << "Из города " << i + 1
            << " в новый город: ";
        cin >> distance;

        cities[i].push_back(distance > 0 ? distance : INF);

        cout << "Из нового города в город "
            << i + 1 << ": ";
        cin >> distance;

        newRow.push_back(distance > 0 ? distance : INF);
    }

    newRow.push_back(INF);
    cities.push_back(newRow);
}


void deleteCity() {
    int index;

    cout << "Номер удаляемого города: ";
    cin >> index;

    index--;

    if (index < 0 || index >= cities.size()
        || cities.size() <= 8) {
        cout << "Нельзя удалить город!\n";
        return;
    }

    cities.erase(cities.begin() + index);

    for (int i = 0; i < cities.size(); i++)
        cities[i].erase(cities[i].begin() + index);
}

void editRoad() {
    int a, b, distance;

    cout << "Начальный город: ";
    cin >> a;

    cout << "Конечный город: ";
    cin >> b;

    if (a < 1 || a > cities.size() ||
        b < 1 || b > cities.size() || a == b) {
        cout << "Некорректные номера городов!\n";
        return;
    }

    cout << "Расстояние (0 - удалить дорогу): ";
    cin >> distance;

    if (distance > 0)
        cities[a - 1][b - 1] = distance;
    else
        cities[a - 1][b - 1] = INF;
}


void geneticAlgorithm() {
    int populationSize;
    int childrenCount;
    int evoCount;
    double mutationChance;

    cout << "Размер популяции: ";
    cin >> populationSize;

    cout << "Количество потомков (четное): ";
    cin >> childrenCount;

    cout << "Количество эволюций: ";
    cin >> evoCount;

    cout << "Процент мутаций: ";
    cin >> mutationChance;

    if (populationSize < 2 || childrenCount < 2 ||
        childrenCount % 2 != 0 || evoCount < 1 ||
        mutationChance < 0 || mutationChance > 100) {
        cout << "Некорректные параметры!\n";
        return;
    }

    vector<Route> population;

    
    for (int i = 0; i < populationSize; i++)
        population.push_back(createRoute());

 
    for (int gen = 1; gen <= evoCount; gen++) {

        sort(population.begin(), population.end(), compare);

        vector<Route> children;

      
        for (int i = 0; i < childrenCount / 2; i++) {

            int a = rand() % populationSize;
            int b = rand() % populationSize;

            while (a == b)
                b = rand() % populationSize;

            Route child1 = crossover(population[a],
                population[b]);

            Route child2 = crossover(population[b],
                population[a]);

            mutation(child1, mutationChance);
            mutation(child2, mutationChance);

            children.push_back(child1);
            children.push_back(child2);
        }

        for (Route child : children)
            population.push_back(child);

        
        sort(population.begin(), population.end(), compare);

        population.resize(populationSize);

        cout << "\nПопуляция №" << gen << endl;
        cout << "Лучший маршрут: ";

        printRoute(population[0]);
    }

    cout << "\nИтоговый результат:\n";
    printRoute(population[0]);
}


int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    int choice;

    do {
        cout << "\n1 - Вывести матрицу";
        cout << "\n2 - Добавить город";
        cout << "\n3 - Удалить город";
        cout << "\n4 - Изменить дорогу";
        cout << "\n5 - Запустить алгоритм";
        cout << "\n0 - Выход";
        cout << "\nВаш выбор: ";

        cin >> choice;

        switch (choice) {
        case 1:
            printMatrix();
            break;

        case 2:
            addCity();
            break;

        case 3:
            deleteCity();
            break;

        case 4:
            editRoad();
            break;

        case 5:
            geneticAlgorithm();
            break;

        case 0:
            break;

        default:
            cout << "Неверный выбор!\n";
        }

    } while (choice != 0);

    return 0;
}