# holbertonschool-simple_shell

A simple shell written in C that takes the user's input and runs UNIX commands.

## Features

- Runs commands with their arguments, by name (`ls -l`) or by full path (`/bin/ls`)
- Finds commands using the `PATH`
- Works in interactive and non-interactive mode
- Has two built-in commands: `exit` and `env`

## Compilation

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Interactive mode:

```
$ ./hsh
#cisfun$ echo Hello
Hello
#cisfun$ qwerty
./hsh: 2: qwerty: not found
#cisfun$ exit
$
```

Non-interactive mode:

```
$ echo "echo Hello" | ./hsh
Hello
```

Use `exit` or Ctrl+D to leave the shell.

## Manual

```
man ./man_1_simple_shell
```
