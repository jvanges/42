*This project has been created as part of the 42 curriculum by jvan-ges.*

# Minishell

## Description

Minishell is a small Unix shell written in C as part of the 42 curriculum. It
recreates Bash's essential interactive behavior while providing practical
experience with lexical analysis, parsing, process creation, file descriptors,
signals, and environment variables.

The mandatory features include:

- an interactive prompt and command history through GNU Readline;
- single and double quote handling;
- environment variable and `$?` expansion, including unquoted field splitting;
- input, output, append, and here-document redirections (`<`, `>`, `>>`, `<<`);
- pipelines with an arbitrary number of commands;
- executable lookup through `PATH`, relative paths, and absolute paths;
- Bash-like handling of `ctrl-C`, `ctrl-D`, and `ctrl-\`;
- the built-ins `echo`, `cd`, `pwd`, `export`, `unset`, `env`, and `exit`.

The bonus operators (`&&`, `||`, parentheses) and wildcards are not implemented.

## Instructions

### Requirements

- a C compiler compatible with `cc`;
- `make`;
- GNU Readline, including its development headers.

On Debian or Ubuntu, the Readline dependency can be installed with:

```sh
sudo apt-get install libreadline-dev
```

### Compilation

```sh
make
```

This builds the bundled `libft` and produces the `minishell` executable. The
Makefile also provides the usual maintenance targets:

```sh
make clean   # Remove object and dependency files
make fclean  # Also remove the executable and libft archive
make re      # Rebuild everything
```

### Execution

Start the interactive shell with:

```sh
./minishell
```

Commands can also be supplied on standard input, which is useful for testing:

```sh
printf 'echo hello | cat\nexit\n' | ./minishell
```

Examples of supported commands:

```sh
export NAME=world
echo "Hello $NAME"
cat <<EOF | wc -l
one
two
EOF
```

### Tests

The functional tests use only Python's standard library:

```sh
python3 -I tests/test_minishell.py
python3 -I tests/test_signals.py
```

The signal test must run on a Unix system with pseudo-terminal support. Memory
checks can additionally be run with Valgrind, for example:

```sh
printf 'echo hello\nexit\n' | valgrind --leak-check=full ./minishell
```

## Technical overview

The lexer preserves quotes until expansion so that quoted and unquoted variable
content can be distinguished. The parser builds a pipeline of simple commands,
each with its own ordered redirection list. Here-documents are collected before
execution. A built-in without a pipeline runs in the parent process so that
changes to the environment or working directory persist; other commands run in
child processes with the appropriate pipe and redirection descriptors.

Only one global variable is used. It stores the number of the last received
signal and provides no access to the shell's data structures.

## Resources

- [GNU Bash Reference Manual](https://www.gnu.org/software/bash/manual/bash.html)
- [GNU Readline documentation](https://tiswww.case.edu/php/chet/readline/rltop.html)
- Linux manual pages: `fork(2)`, `execve(2)`, `pipe(2)`, `dup2(2)`, `waitpid(2)`,
  `sigaction(2)`, `open(2)`, `chdir(2)`, and `getcwd(3)`
- [POSIX Shell Command Language](https://pubs.opengroup.org/onlinepubs/9699919799/utilities/V3_chap02.html)

### AI usage

Claude Code was used to help design and implement the lexer, parser, expansion
logic, execution engine, built-ins, tests, and documentation. It was also used to
run compilation, Norminette, functional tests, pseudo-terminal signal tests, and
Valgrind checks. Generated behavior was compared with Bash in targeted cases.
As required by the curriculum, the submitted code should be reviewed, tested,
and fully understood by the student before the defense.
