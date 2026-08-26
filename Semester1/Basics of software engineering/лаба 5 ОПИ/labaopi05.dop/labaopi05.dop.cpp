#include <iostream>
using namespace std;
char s[20];
int main()
{
	setlocale(LC_CTYPE, "Rus");
	bool t=true;
	int i=0, n=0;
	while (t == true)
	{
		cin >> s[i];
		if (s[i] == '.')
		{
			cin >> s[i + 1];
			cin >> s[i + 2];
			cin >> s[i + 3];
			t = false;
		}
		++i;
		++n;
	}
	n += 2;
	//if (s[n-2])
		cout << s[n-2];
}