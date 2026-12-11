/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handler.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/10 23:19:00 by obouchou          #+#    #+#             */
/*   Updated: 2025/02/11 18:36:17 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

static void	close_pipes(t_bns *d)
{
	int	i;

	i = 0;
	while (i < (d->nb_cmd - 1) * 2)
	{
		close(d->pipe[i]);
		i++;
	}
}

void	close_fds(t_bns *d)
{
	if (d->infile != -1)
		close(d->infile);
	if (d->outfile != -1)
		close(d->outfile);
	close_pipes(d);
}

void	exit_errors(int exit_status, t_bns *d)
{
	if (d)
	{
		if (d->pids)
			free(d->pids);
		if (d->pipe)
			free(d->pipe);
		if (d->cmd_options)
			ft_free(d->cmd_options);
		if (d->cmd_path)
			free(d->cmd_path);
	}
	exit(exit_status);
}

void	ft_free(char **str)
{
	int	i;

	i = 0;
	while (str[i])
		free(str[i++]);
	free(str);
}
