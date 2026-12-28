#include "shell.h"

/**
 * print_environment - Prints the current environment
 */
void print_environment(void)
{
	int i = 0;

	while (environ[i] != NULL)
	{
		printf("%s\n", environ[i]);
		i++;
	}
	fflush(stdout);
}
