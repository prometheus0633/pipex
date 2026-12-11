/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getting_path_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 11:49:38 by obouchou          #+#    #+#             */
/*   Updated: 2025/03/01 10:05:42 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

static void	check_scripts(char **cmd)
{
	int		fd;
	char	buf[2];

	if (!access(cmd[0], F_OK | X_OK) && (cmd[0][0] != '/' && cmd[0][0] != '.'))
	{
		fd = open(cmd[0], O_RDONLY);
		if (fd >= 0 && read(fd, buf, 2) == 2)
		{
			if (buf[0] == '#' && buf[1] == '!')
			{
				ft_putstr_fd("Not a valid executable: ", 2);
				ft_putendl_fd(cmd[0], 2);
				close(fd);
				exit(127);
			}
		}
		close(fd);
	}
}

static char	*get_full_path(char *to_find, char **envp)
{
	int		i;
	int		j;
	char	*path;

	if (!to_find || !envp)
		return (NULL);
	i = 0;
	while (envp[i])
	{
		j = 0;
		while (envp[i][j] && envp[i][j] != '=')
			j++;
		path = ft_substr(envp[i], 0, j);
		if (!ft_strncmp(path, to_find, ft_strlen(to_find)))
		{
			free(path);
			return (envp[i] + j + 1);
		}
		free(path);
		i++;
	}
	return (NULL);
}

char	*get_path(char *cmd, t_bns *d)
{
	char	**scmd;
	char	*final_path;
	char	*exec;
	char	**full_path;
	int		i;

	i = 0;
	full_path = ft_split(get_full_path("PATH", d->envp), ":");
	if (!full_path)
		return (NULL);
	scmd = ft_split(cmd, " 	");
	while (full_path[i])
	{
		final_path = ft_strjoin(full_path[i], "/");
		exec = ft_strjoin(final_path, scmd[0]);
		free(final_path);
		if (!access(exec, F_OK | X_OK))
			return (ft_free(scmd), ft_free(full_path), exec);
		free(exec);
		i++;
	}
	ft_free(full_path);
	ft_free(scmd);
	return (NULL);
}

static void	check_input(t_bns *d)
{
	check_scripts(d->cmd_options);
	if (d->cmd_options[0][0] == '/' || d->cmd_options[0][0] == '.')
	{
		if (!access(d->cmd_options[0], F_OK | X_OK))
			d->cmd_path = ft_strdup(d->cmd_options[0]);
		else
		{
			perror(d->cmd_options[0]);
			ft_free(d->cmd_options);
			exit(127);
		}
	}
	else
		d->cmd_path = get_path(d->cmd_options[0], d);
}

void	input(t_bns *d)
{
	d->cmd_options = ft_split(d->av[d->child + 2 + d->h_doc], " 	");
	if (!d->cmd_options || !d->cmd_options[0])
	{
		if (d->cmd_options)
		{
			ft_free(d->cmd_options);
			free(d->pids);
			free(d->pipe);
			ft_putstr_fd("zsh: permission denied: \n", 2);
			exit(1);
		}
		exit(EXIT_FAILURE);
	}
	check_input(d);
	if (!d->cmd_path)
	{
		ft_free(d->cmd_options);
		free(d->pids);
		free(d->pipe);
		perror("pipex: command not found ");
		if (d->child == d->nb_cmd - 1)
			exit(127);
		else
			exit(0);
	}
}
