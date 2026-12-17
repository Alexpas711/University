#include "graph.h"
#include <iostream>
using namespace std;

namespace GraphLib {
	int vertexCount = 0;
	bool directed = false;
	string vertices[100];
	int weight[100][100];

	int indexOf(string v) {
		for (int i = 0; i < vertexCount; i++)
			if (vertices[i] == v)
				return i;
		return -1;
	}

	void init(bool isDirected) {
		vertexCount = 0;
		directed = isDirected;
		for (int i = 0; i < 100; i++)
			for (int j = 0; j < 100; j++)
				weight[i][j] = 0;
	}

	void addVertex(string v) {
		vertices[vertexCount++] = v;
	}

	void addEdge(string from, string to, int w) {
		int f = indexOf(from);
		int t = indexOf(to);
		if (f == -1 || t == -1) return;
		weight[f][t] = w;
		if (!directed)
			weight[t][f] = w;
	}

	void removeVertex(string v) {
		int idx = indexOf(v);
		if (idx == -1) return;
		for (int i = idx; i < vertexCount - 1; i++) {
			vertices[i] = vertices[i + 1];
			for (int j = 0; j < 100; j++) {
				weight[i][j] = weight[i + 1][j];
				weight[j][i] = weight[j][i + 1];
			}
		}
		vertexCount--;
	}

	void removeEdge(string from, string to) {
		int f = indexOf(from);
		int t = indexOf(to);
		if (f == -1 || t == -1) return;
		weight[f][t] = 0;
		if (!directed)
			weight[t][f] = 0;
	}

	void getNeighbors(string v) {
		int idx = indexOf(v);
		if (idx == -1) return;
		cout << "Neighbors of " << v << ": ";
		for (int i = 0; i < vertexCount; i++)
			if (weight[idx][i] != 0)
				cout << vertices[i] << "(" << weight[idx][i] << ") ";
		cout << endl;
	}

	void shortestPath(string start, string end) {
		int s = indexOf(start);
		int e = indexOf(end);
		if (s == -1 || e == -1) return;

		int dist[100];
		bool visited[100];
		int prev[100];

		for (int i = 0; i < vertexCount; i++) {
			dist[i] = 1e9;
			visited[i] = false;
			prev[i] = -1;
		}
		dist[s] = 0;

		for (int i = 0; i < vertexCount; i++) {
			int u = -1;
			for (int j = 0; j < vertexCount; j++)
				if (!visited[j] && (u == -1 || dist[j] < dist[u]))
					u = j;
			if (dist[u] == 1e9) break;
			visited[u] = true;
			for (int v = 0; v < vertexCount; v++)
				if (weight[u][v] != 0 && dist[u] + weight[u][v] < dist[v]) {
					dist[v] = dist[u] + weight[u][v];
					prev[v] = u;
				}
		}

		if (dist[e] == 1e9) {
			cout << "No path found" << endl;
			return;
		}

		int path[100];
		int pathSize = 0;
		for (int v = e; v != -1; v = prev[v])
			path[pathSize++] = v;

		cout << "Shortest path from " << start << " to " << end << ": ";
		for (int i = pathSize - 1; i >= 0; i--)
			cout << vertices[path[i]] << (i > 0 ? " -> " : "");
		cout << " (distance: " << dist[e] << ")" << endl;
	}

	void print() {
		cout << "Adjacency list:" << endl;
		for (int i = 0; i < vertexCount; i++) {
			cout << vertices[i] << ": ";
			for (int j = 0; j < vertexCount; j++)
				if (weight[i][j] != 0)
					cout << vertices[j] << "(" << weight[i][j] << ") ";
			cout << endl;
		}
	}
}