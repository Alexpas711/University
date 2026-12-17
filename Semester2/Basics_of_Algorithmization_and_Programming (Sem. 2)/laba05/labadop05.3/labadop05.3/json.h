#ifndef JSON_H
#define JSON_H
#include <string>
using namespace std;

namespace JsonLib {
	void setField(string key, string val);
	string getField(string key);
	string serialize();
	void parse(string json);
	void print();
}
#endif