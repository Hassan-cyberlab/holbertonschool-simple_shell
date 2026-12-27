#include "shell.h"

/**
 * execute_command - Forks a child process and executes a command
 * @cmd: The command path to execute
 * @prog_name: The name of the shell program (argv[0])
 */
void execute_command(char *cmd, char *prog_name)
{
	pid_t pid;
	int status;
	char *args[2];

	args[0] = cmd;
	args[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		return;
	}

	if (pid == 0)
	{
		if (execve(cmd, args, environ) == -1)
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
