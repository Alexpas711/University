#include <iostream>
#include "json.h"
using namespace std;
using namespace JsonLib;

int main() {
	setField("name", "John");
	setField("city", "Moscow");
	setField("age", "25");

	cout << "Serialized:" << endl;
	print();

	cout << "\nget(name): " << getField("name") << endl;
	cout << "get(city): " << getField("city") << endl;

	string jsonStr = "{\"country\": \"Russia\", \"language\": \"Russian\"}";
	cout << "\nParsing: " << jsonStr << endl;
	parse(jsonStr);
	print();

	cout << "\nget(country): " << getField("country") << endl;

	return 0;
}