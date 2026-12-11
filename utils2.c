/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 04:07:25 by obouchou          #+#    #+#             */
/*   Updated: 2025/02/11 18:09:17 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_free(char **str)
{
	int	i;

	i = 0;
	while (str[i])
		free(str[i++]);
	free(str);
}

void	ft_perror(void)
{
	perror("error");
	exit(1);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s2 && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

void	my_perror(char *str)
{
	ft_putstr_fd(str, 2);
	exit(0);
}

void	check_scripts(char **cmd)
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
	}
}
