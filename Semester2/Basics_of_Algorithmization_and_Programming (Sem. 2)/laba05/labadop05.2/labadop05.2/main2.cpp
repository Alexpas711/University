#include <iostream>
#include "graph.h"
using namespace std;
using namespace GraphLib;

int main() {
	init(false);

	addVertex("Moscow");
	addVertex("Paris");
	addVertex("Berlin");
	addVertex("Rome");
	addVertex("Madrid");

	addEdge("Moscow", "Berlin", 5);
	addEdge("Moscow", "Paris", 8);
	addEdge("Berlin", "Rome", 4);
	addEdge("Paris", "Madrid", 3);
	addEdge("Rome", "Madrid", 6);
	addEdge("Berlin", "Paris", 2);

	cout << "Graph:" << endl;
	print();

	cout << endl;
	getNeighbors("Moscow");
	getNeighbors("Berlin");

	cout << endl;
	shortestPath("Moscow", "Madrid");
	shortestPath("Moscow", "Rome");

	cout << "\nRemoving edge Berlin-Rome..." << endl;
	removeEdge("Berlin", "Rome");
	shortestPath("Moscow", "Rome");

	cout << "\nRemoving vertex Paris..." << endl;
	removeVertex("Paris");
	print();

	return 0;
}