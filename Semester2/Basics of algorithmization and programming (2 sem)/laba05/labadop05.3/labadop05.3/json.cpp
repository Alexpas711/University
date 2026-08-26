#include "json.h"
#include <iostream>
using namespace std;

namespace JsonLib {
	string keys[100];
	string values[100];
	int keyCount = 0;

	void setField(string key, string val) {
		for (int i = 0; i < keyCount; i++)
			if (keys[i] == key) {
				values[i] = val;
				return;
			}
		keys[keyCount] = key;
		values[keyCount] = val;
		keyCount++;
	}

	string getField(string key) {
		for (int i = 0; i < keyCount; i++)
			if (keys[i] == key)
				return values[i];
		return "";
	}

	string serialize() {
		string result = "{";
		for (int i = 0; i < keyCount; i++) {
			result += "\"" + keys[i] + "\": \"" + values[i] + "\"";
			if (i < keyCount - 1)
				result += ", ";
		}
		result += "}";
		return result;
	}

	void parse(string json) {
		keyCount = 0;
		int i = 0;
		while (i < json.size()) {
			if (json[i] == '"') {
				string key = "";
				i++;
				while (json[i] != '"') key += json[i++];
				i++;
				while (json[i] != '"') i++;
				i++;
				string val = "";
				while (json[i] != '"') val += json[i++];
				i++;
				setField(key, val);
			}
			i++;
		}
	}

	void print() {
		cout << serialize() << endl;
	}
}