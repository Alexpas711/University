#include <stdio.h>
int main()
{
	char s[256];
	int i = 0, n = 0;
	puts ("Input string: ");
	gets_s (s);
	for (i = 0; s[i] != 0; i++) {
		if (s[i] != ' ' && s[i+1] == ' ' || s[i + 1] == '\0')
			putchar(s[i]);
	}
}