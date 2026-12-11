/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 06:27:26 by obouchou          #+#    #+#             */
/*   Updated: 2025/03/01 09:39:32 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	exec_part_2(char *path, char **cmd, char **envp)
{
	if (execve(path, cmd, envp) == -1)
	{
		ft_putstr_fd("command not found:", 2);
		ft_putendl_fd(cmd[0], 2);
		ft_free(cmd);
		exit(127);
	}
	free(path);
	ft_free(cmd);
}

void	check_input(char **cmd, char **path, char **envp)
{
	if (!cmd || !cmd[0])
	{
		if (cmd)
		{
			ft_free(cmd);
			ft_putstr_fd("zsh: permission denied: \n", 2);
			exit(1);
		}
		exit(EXIT_FAILURE);
	}
	check_scripts(cmd);
	if (cmd[0][0] == '/' || cmd[0][0] == '.')
	{
		if (!access(cmd[0], F_OK | X_OK))
			*path = cmd[0];
		else
		{
			perror(cmd[0]);
			ft_free(cmd);
			exit(127);
		}
	}
	else
		*path = get_path(cmd[0], envp);
}

void	exec(char *av, char **envp)
{
	char	**cmd;
	char	*path;

	cmd = ft_split(av, " 	");
	check_input(cmd, &path, envp);
	if (!path)
	{
		ft_free(cmd);
		ft_perror();
	}
	exec_part_2(path, cmd, envp);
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

char	*get_path(char *cmd, char **envp)
{
	char	**scmd;
	char	*final_path;
	char	*exec;
	char	**full_path;
	int		i;

	i = 0;
	full_path = ft_split(get_full_path("PATH", envp), ":");
	if (!full_path)
		return (NULL);
	scmd = ft_split(cmd, " ");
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
	return (cmd);
}
