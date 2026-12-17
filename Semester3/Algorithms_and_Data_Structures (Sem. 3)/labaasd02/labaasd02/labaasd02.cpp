#include <iostream>
#include <stack>
#include <queue>
using namespace std;

int matrix[10][10] =
{
    {0, 1, 0, 0, 1, 0, 0, 0, 0, 0},
    {1, 0, 0, 0, 0, 0, 1, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 1, 0},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 1, 1, 0, 0, 0, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 1, 1, 0, 0, 0, 1, 0, 0, 0},
    {0, 0, 0, 1, 0, 1, 0, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}
};

void BFS_matrix(int start) {
	queue<int> q;
	bool visit[10] = { false };
	q.push(start);
	visit[start] = true;
	while (!q.empty()) {
		int current = q.front();
		q.pop();
		cout << current + 1 << " ";
		for (int i = 0; i < 10; i++) {
			if (matrix[current][i] == 1 && !visit[i]) {
				q.push(i);
				visit[i] = true;
			}
		}
	}
}

void DFS_matrix(int start) {
	stack<int> s;
	bool visit[10] = { false };
	s.push(start);
	visit[start] = true;
	while (!s.empty()) {
		int current = s.top();
		s.pop();
		cout << current + 1 << " ";
		for (int i = 0; i < 10; i++) {
			if (matrix[current][i] == 1 && !visit[i]) {
				s.push(i);
				visit[i] = true;
			}
		}
	}
}

struct Edge {
	int start;
	int finish;
};

Edge edges[] = {
	{1, 2}, {1, 5},
	{2, 1}, {2, 7}, {2, 8},
	{3, 8},
	{4, 6}, {4, 9},
	{5, 1}, {5, 6},
	{6, 4}, {6, 5}, {6, 9},
	{7, 2}, {7, 8},
	{8, 2}, {8, 3}, {8, 7},
	{9, 4}, {9, 6}, {9, 10},
	{10, 9}
};

void BFS_edges(int start) {
	queue<int> q;
	bool visit[10] = { false };
	q.push(start);
	visit[start - 1] = true;
	while (!q.empty()) {
		int current = q.front();
		q.pop();
		cout << current << " ";
		for (Edge e : edges) {
			if (e.start == current && !visit[e.finish - 1]) {
				q.push(e.finish);
				visit[e.finish - 1] = true;
			}
			else if (e.finish == current && !visit[e.start - 1]) {
				q.push(e.start);
				visit[e.start - 1] = true;
			}
		}
	}
}

void DFS_edges(int start) {
	stack<int> s;
	bool visit[10] = { false };
	s.push(start);
	visit[start - 1] = true;
	while (!s.empty()) {
		int current = s.top();
		s.pop();
		cout << current << " ";
		for (Edge e : edges) {
			if (e.start == current && !visit[e.finish - 1]) {
				s.push(e.finish);
				visit[e.finish - 1] = true;
			}
			else if (e.finish == current && !visit[e.start - 1]) {
				s.push(e.start);
				visit[e.start - 1] = true;
			}
		}
	}
}
	
int* list[10]{
	new int[2] {2, 5},
	new int[3] {1, 7, 8},
	new int[1] {8},
	new int[2] {6, 9},
	new int[2] {1, 6},
	new int[3] {4, 5, 9},
	new int[2] {2, 8},
	new int[3] {2, 3, 7},
	new int[3] {4, 6, 10},
	new int[1] {9}
};

int sizes[10] = { 2, 3, 1, 2, 2, 3, 2, 3, 3, 1 };

void BFS_list(int start) {
	queue<int> q;
	bool visit[10] = { false };
	q.push(start);
	visit[start] = true;
	while (!q.empty()) {
		int current = q.front();
		q.pop();
		cout << current + 1 << " ";
		for (int i = 0; i < sizes[current]; i++) {
			int near = list[current][i] - 1;
			if (!visit[near]) {
				q.push(near);
				visit[near] = true;
			}
		}
	}
}

void DFS_list(int start) {
	stack<int> s;
	bool visit[10] = { false };
	s.push(start);
	visit[start] = true;
	while (!s.empty()) {
		int current = s.top();
		s.pop();
		cout << current + 1 << " ";
		for (int i = 0; i < sizes[current]; i++) {
			int near = list[current][i] - 1;
			if (!visit[near]) {
				s.push(near);
				visit[near] = true;
			}
		}
	}
}
int main() {
	setlocale(LC_CTYPE, "rus");
	int start;
	cout << "Введите стартовую вершину графа (1 - 10): ";
	cin >> start;
	if (start < 1 || start > 10) {
		cout << "Ошибка ввода";
		return 1;
	}

	cout << "Матрица смежности\n";
	cout << "Поиск в ширину: ";
	BFS_matrix(start - 1);
	cout << "\nПоиск в глубину: ";
	DFS_matrix(start - 1);

	cout << "\nСписок ребер\n";
	cout << "Поиск в ширину: ";
	BFS_edges(start);
	cout << "\nПоиск в глубину: ";
	DFS_edges(start);

	cout << "\nСписок смежности\n";
	cout << "Поиск в ширину: ";
	BFS_list(start - 1);
	cout << "\nПоиск в глубину: ";
	DFS_list(start - 1);

	return 0;
}