#include "shell.h"

/**
 * main - Entry point for Simple shell 0.1
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: 0 on success
 */
int main(int argc, char **argv)
{
	char *line = NULL, *cmd;
	size_t len = 0, cmd_len;
	ssize_t nread;

	(void)argc;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		if (nread > 0 && line[nread - 1] == '\n')
			line[nread - 1] = '\0';

		cmd = line;
		while (*cmd == ' ' || *cmd == '\t')
			cmd++;

		cmd_len = strlen(cmd);
		while (cmd_len > 0 && (cmd[cmd_len - 1] == ' ' || cmd[cmd_len - 1] == '\t'))
			cmd[--cmd_len] = '\0';

		if (cmd[0] == '\0')
			continue;

		execute_command(cmd, argv[0]);
	}

	free(line);
	return (0);
}
