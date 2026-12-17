#include <iostream>
using namespace std;
char s[20];
int main()
{
	setlocale(LC_CTYPE, "Rus");
	bool t = true;
	int i = 0, n = 0;
	cout << "Введите название поректа: ";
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
	if (s[n - 2] == 'c' && s[n - 1] == 'p' && s[n] == 'p')
	{
		cout << "C:>Users>User>Desktop>Проекты>";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		for (i = 0; i <= n; ++i)
		{
			cout << s[i];
		}
	}
	if (s[n - 2] == 's' && s[n - 1] == 'l' && s[n] == 'n')
	{
		cout << "C:>Users>User>Desktop>Проекты>";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		for (i = 0; i <= n; ++i)
		{
			cout << s[i];
		}
	}
	if (s[n - 2] == 'e' && s[n - 1] == 'x' && s[n] == 'e')
	{
		cout << "C:>Users>User>Desktop>Проекты>";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		cout << "x64>Debug>";
		for (i = 0; i <= n; ++i)
		{
			cout << s[i];
		}
	}
	if (s[n - 2] == 'p' && s[n - 1] == 'd' && s[n] == 'b')
	{
		cout << "C:>Users>User>Desktop>Проекты>";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		cout << "x64>Debug>";
		for (i = 0; i <= n; ++i)
		{
			cout << s[i];
		}
	}
	if (s[n - 2] == 'i' && s[n - 1] == 'd' && s[n] == 'b')
	{
		cout << "C:>Users>User>Desktop>Проекты>";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		cout << "x64>Debug>";
		for (i = 0; i <= n; ++i)
		{
			cout << s[i];
		}
	}
	if (s[n - 2] == 'l' && s[n - 1] == 'o' && s[n] == 'g')
	{
		cout << "C:>Users>User>Desktop>Проекты>";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		cout << "x64>Debug>";
		for (i = 0; i <= n; ++i)
		{
			cout << s[i];
		}
	}
	if (s[n - 2] == 'o' && s[n - 1] == 'b' && s[n] == 'g')
	{
		cout << "C:>Users>User>Desktop>Проекты>";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		cout << "x64>Debug>";
		for (i = 0; i <= n; ++i)
		{
			cout << s[i];
		}
	}
	if (s[n - 2] == 'i' && s[n - 1] == 'l' && s[n] == 'k')
	{
		cout << "C:>Users>User>Desktop>Проекты>";
		for (i = 0; i < n - 3; ++i)
		{
			cout << s[i];
		}
		cout << ">";
		cout << "x64>Debug>";
		for (i = 0; i <= n; ++i)
		{
			cout << s[i];
		}
	}
}


