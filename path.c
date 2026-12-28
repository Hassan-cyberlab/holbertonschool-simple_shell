#include "shell.h"

/**
 * get_path_value - Gets the value of PATH from the environment
 *
 * Return: The value of PATH, or NULL if it is not set
 */
char *get_path_value(void)
{
	int i = 0;

	while (environ[i] != NULL)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
		i++;
	}
	return (NULL);
}

/**
 * search_directories - Looks for a command in a list of directories
 * @directories: Directories separated by ':'
 * @command: Name of the command
 *
 * Return: Full path of the command, or NULL if not found
 */
char *search_directories(char *directories, char *command)
{
	char *directory, *full_path;
	struct stat info;

	directory = strtok(directories, ":");
	while (directory != NULL)
	{
		full_path = malloc(strlen(directory) + strlen(command) + 2);
		if (full_path == NULL)
			return (NULL);

		sprintf(full_path, "%s/%s", directory, command);
		if (stat(full_path, &info) == 0)
			return (full_path);

		free(full_path);
		directory = strtok(NULL, ":");
	}
	return (NULL);
}

/**
 * find_command - Finds the full path of a command
 * @command: Name or path of the command
 *
 * Return: Full path (must be freed), or NULL if not found
 */
char *find_command(char *command)
{
	char *path_value, *path_copy, *full_path;
	struct stat info;

	if (strchr(command, '/') != NULL)
	{
		if (stat(command, &info) == 0)
			return (strdup(command));
		return (NULL);
	}

	path_value = get_path_value();
	if (path_value == NULL)
		return (NULL);

	path_copy = strdup(path_value);
	if (path_copy == NULL)
		return (NULL);

	full_path = search_directories(path_copy, command);
	free(path_copy);
	return (full_path);
}
