#include <stdio.h>
int main()
{
	char s[256];
	int i, count;
	puts("Enter string: ");
	gets_s(s, sizeof(s));
	for (count = i = 0; s[i] != 0; i++)
	{
		if (s[i] == '(')  count++;
		if (s[i] == ')')  count--;
		if (count < 0) {
			puts("Not Ok\n");
			return 0;
		}
	}
	if (!count)
		puts("Ok\n");
	else
		puts("Not Ok\n");
	return 0;
}
