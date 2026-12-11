*This project has been created as part of the 42 curriculum by obouchou.*

# pipex

A program that reproduces the behaviour of a shell pipeline, using `fork`, `pipe`, `dup2` and `execve`.

## Usage

```bash
./pipex infile "cmd1" "cmd2" outfile
```

behaves like:

```bash
< infile cmd1 | cmd2 > outfile
```

Example:

```bash
./pipex input.txt "grep error" "wc -l" result.txt
```

## Bonus

**Any number of commands**

```bash
./pipex_bonus infile "cmd1" "cmd2" "cmd3" ... "cmdN" outfile
# same as: < infile cmd1 | cmd2 | cmd3 ... | cmdN > outfile
```

**here_doc**

```bash
./pipex_bonus here_doc LIMITER "cmd1" "cmd2" outfile
# same as: cmd1 << LIMITER | cmd2 >> outfile
```

## Build

```bash
make          # builds pipex
make bonus    # builds pipex_bonus
```

## How it works

1. Open the input and output files
2. For each command, create a pipe and `fork` a child process
3. In the child, use `dup2` to connect standard input and output to the right pipe ends (or files), then run the command with `execve`
4. The command is found by searching each directory of the `PATH` environment variable
5. The parent closes unused file descriptors and waits for every child, then exits with the last command's status

## What I learned

- How Unix processes and pipes work under the hood
- File descriptor management, and how a single unclosed pipe end can make a pipeline hang
- How a shell resolves commands through `PATH`
- These are the foundations I later reused to build [minishell](https://github.com/Prometheus0633/minishell)
