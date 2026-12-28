#include "shell.h"

/**
 * run_program - Runs a program in a child process and waits for it
 * @full_path: Full path of the program
 * @args: Arguments of the program
 * @prog_name: The name of the shell program (argv[0])
 * @line_count: Number of the current line
 *
 * Return: Exit status of the program
 */
int run_program(char *full_path, char **args, char *prog_name, int line_count)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		return (1);
	}

	if (pid == 0)
	{
		execve(full_path, args, environ);
		fprintf(stderr, "%s: %d: %s: Permission denied\n",
			prog_name, line_count, args[0]);
		_exit(126);
	}

	wait(&status);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (128 + WTERMSIG(status));
}

/**
 * execute_command - Splits a command line and runs the command
 * @cmd: The command line to parse and execute
 * @prog_name: The name of the shell program (argv[0])
 * @line_count: Number of the current line
 *
 * Return: Exit status of the command, 127 if it is not found
 */
int execute_command(char *cmd, char *prog_name, int line_count)
{
	int status, i = 0;
	char *args[64];
	char *token, *full_path;

	token = strtok(cmd, " \t");
	while (token != NULL && i < 63)
	{
		args[i++] = token;
		token = strtok(NULL, " \t");
	}
	args[i] = NULL;

	if (args[0] == NULL)
		return (0);

	full_path = find_command(args[0]);
	if (full_path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n",
			prog_name, line_count, args[0]);
		return (127);
	}

	status = run_program(full_path, args, prog_name, line_count);
	free(full_path);
	return (status);
}
