#include "shell.h"

/**
 * trim_line - Removes spaces, tabs and the new line around a command
 * @line: The line to trim
 *
 * Return: Pointer to the start of the command
 */
char *trim_line(char *line)
{
	size_t length;

	while (*line == ' ' || *line == '\t')
		line++;

	length = strlen(line);
	while (length > 0 && strchr(" \t\n", line[length - 1]) != NULL)
		line[--length] = '\0';

	return (line);
}

/**
 * main - Entry point for the simple shell
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: Exit status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL, *cmd;
	size_t len = 0;
	int line_count = 0, status = 0;

	(void)argc;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		if (getline(&line, &len, stdin) == -1)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			break;
		}
		line_count++;

		cmd = trim_line(line);
		if (cmd[0] == '\0')
			continue;

		if (strcmp(cmd, "exit") == 0)
			break;

		if (strcmp(cmd, "env") == 0)
		{
			print_environment();
			status = 0;
			continue;
		}

		status = execute_command(cmd, argv[0], line_count);
	}

	free(line);
	return (status);
}
