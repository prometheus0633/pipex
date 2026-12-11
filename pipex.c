/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 04:08:22 by obouchou          #+#    #+#             */
/*   Updated: 2025/02/27 05:26:40 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	child_process(char **av, int *pipe_fds, char **envp)
{
	int	fd;

	fd = open(av[1], O_RDONLY, 0777);
	if (fd == -1)
	{
		close(pipe_fds[0]);
		close(pipe_fds[1]);
		ft_perror();
	}
	dup2(fd, STDIN_FILENO);
	dup2(pipe_fds[1], STDOUT_FILENO);
	close(fd);
	close(pipe_fds[1]);
	close(pipe_fds[0]);
	exec(av[2], envp);
	exit(127);
}

static void	parent_process(char **av, int *pipe_fds, char **envp)
{
	int	fd;

	fd = open(av[4], O_CREAT | O_WRONLY | O_TRUNC, 0777);
	if (fd == -1)
	{
		close(pipe_fds[0]);
		close(pipe_fds[1]);
		ft_perror();
	}
	dup2(fd, 1);
	dup2(pipe_fds[0], 0);
	close(fd);
	close(pipe_fds[1]);
	close(pipe_fds[0]);
	exec(av[3], envp);
	exit(127);
}

int	ft_exit_check(char **av)
{
	int	fd;

	fd = open(av[4], O_CREAT | O_WRONLY | O_TRUNC, 0777);
	if ((fd) == -1)
		return (1);
	else
		close(fd);
	return (0);
}

static int	last_handle(int pid1, int pid2)
{
	int	status;

	waitpid(pid1, &status, 0);
	waitpid(pid2, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

int	main(int ac, char **av, char **envp)
{
	int	pipe_fds[2];
	int	pid1;
	int	pid2;

	if (ac != 5)
		my_perror("bad input.\n");
	if (pipe(pipe_fds) == -1)
		ft_perror();
	pid1 = fork();
	if (pid1 == -1)
		ft_perror();
	if (!pid1)
		child_process(av, pipe_fds, envp);
	pid2 = fork();
	if (pid2 == -1)
		ft_perror();
	if (!pid2)
		parent_process(av, pipe_fds, envp);
	if (ft_exit_check(av) == 1)
		return (close(pipe_fds[0]), close(pipe_fds[1]), waitpid(pid1, NULL, 0),
			waitpid(pid2, NULL, 0), 1);
	close(pipe_fds[0]);
	close(pipe_fds[1]);
	return (last_handle(pid1, pid2));
}
