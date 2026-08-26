#ifndef GRAPH_H
#define GRAPH_H
#include <string>
using namespace std;

namespace GraphLib {
	extern int vertexCount;
	extern bool directed;
	extern string vertices[100];
	extern int weight[100][100];

	void init(bool isDirected);
	void addVertex(string v);
	void addEdge(string from, string to, int w);
	void removeVertex(string v);
	void removeEdge(string from, string to);
	void getNeighbors(string v);
	void shortestPath(string start, string end);
	void print();
}
#endif