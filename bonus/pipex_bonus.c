/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 10:36:51 by obouchou          #+#    #+#             */
/*   Updated: 2025/02/11 18:35:57 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

static void	handle_io(int input, int output, t_bns *d)
{
	if (dup2(input, STDIN_FILENO) == -1)
		exit_errors(1, d);
	if (dup2(output, STDOUT_FILENO) == -1)
		exit_errors(1, d);
}

static void	child(t_bns *d)
{
	if (d->child == 0)
		handle_io(d->infile, d->pipe[1], d);
	else if (d->child == d->nb_cmd - 1)
		handle_io(d->pipe[2 * d->child - 2], d->outfile, d);
	else
		handle_io(d->pipe[2 * d->child - 2], d->pipe[2 * d->child + 1], d);
	close_fds(d);
	if (d->cmd_options == NULL || d->cmd_path == NULL)
	{
		my_perror("error paths");
		exit(EXIT_FAILURE);
	}
	if (execve(d->cmd_path, d->cmd_options, d->envp) == -1)
	{
		ft_free(d->cmd_options);
		free(d->cmd_path);
		ft_putendl_fd("error execve", 2);
	}
	exit(EXIT_FAILURE);
}

static int	parent(t_bns *d)
{
	pid_t	wpid;
	int		status;
	int		exit_code;

	exit_code = 1;
	close_fds(d);
	d->child--;
	while (d->child >= 0)
	{
		wpid = waitpid(d->pids[d->child], &status, 0);
		if (wpid == d->pids[d->nb_cmd - 1])
		{
			if (WIFEXITED(status))
				exit_code = WEXITSTATUS(status);
		}
		d->child--;
	}
	free(d->pipe);
	free(d->pids);
	return (exit_code);
}

static int	pipex(t_bns *d)
{
	int	exit_code;

	d->child = 0;
	while (d->child < d->nb_cmd)
	{
		d->pids[d->child] = fork();
		if (d->pids[d->child] == -1)
		{
			my_perror("forking failure");
			return (1);
		}
		if (d->pids[d->child] == 0)
		{
			input(d);
			child(d);
			ft_free(d->cmd_options);
			free(d->cmd_path);
		}
		d->child++;
	}
	exit_code = parent(d);
	if (d->h_doc == 1)
		unlink(".hdoc.tmp");
	return (exit_code);
}

int	main(int ac, char **av, char **envp)
{
	t_bns	d;
	int		exit_code;

	if (ac < 5)
	{
		my_perror("error input");
		return (1);
	}
	d = init_things(ac, av, envp);
	exit_code = pipex(&d);
	return (exit_code);
}
