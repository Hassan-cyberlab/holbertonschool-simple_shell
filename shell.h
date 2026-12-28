#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

extern char **environ;

char *trim_line(char *line);
void print_environment(void);
int execute_command(char *cmd, char *prog_name, int line_count);
int run_program(char *full_path, char **args, char *prog_name, int line_count);
char *get_path_value(void);
char *search_directories(char *directories, char *command);
char *find_command(char *command);

#endif /* SHELL_H */
