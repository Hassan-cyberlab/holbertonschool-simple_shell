#include "shell.h"

/**
 * execute_command - Forks a child process and executes a command
 * @cmd: The command line to parse and execute
 * @prog_name: The name of the shell program (argv[0])
 */
void execute_command(char *cmd, char *prog_name)
{
	pid_t pid;
	int status, i = 0;
	char *args[64];
	char *token;

	token = strtok(cmd, " \t");
	while (token != NULL && i < 63)
	{
		args[i++] = token;
		token = strtok(NULL, " \t");
	}
	args[i] = NULL;

	if (args[0] == NULL)
		return;

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		return;
	}

	if (pid == 0)
	{
		if (execve(args[0], args, environ) == -1)
		{
			perror(prog_name);
			exit(EXIT_FAILURE);
		}
	}
	else
	{
		wait(&status);
	}
}
