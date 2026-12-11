/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_handling.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 11:19:34 by obouchou          #+#    #+#             */
/*   Updated: 2025/02/11 18:36:25 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	get_infile(t_bns *d)
{
	if (d->h_doc == 1)
	{
		h_doc(d);
		d->infile = open(".hdoc.tmp", O_RDONLY);
		if (d->infile == -1)
			ft_putstr_fd("failed to open file \n", 2);
	}
	else
	{
		d->infile = open(d->av[1], O_RDONLY, 0777);
		if (d->infile == -1)
			ft_putstr_fd("failed to open file \n", 2);
	}
}

void	get_outfile(t_bns *d)
{
	if (d->h_doc == 1)
		d->outfile = open(d->av[d->ac - 1], O_CREAT | O_WRONLY | O_APPEND,
				0777);
	else
		d->outfile = open(d->av[d->ac - 1], O_CREAT | O_WRONLY | O_TRUNC, 0777);
	if (d->outfile == -1)
		ft_putstr_fd("failed to open file \n", 2);
}

static int	get_nline(char **line)
{
	char	*buff;
	int		i;
	int		r;
	char	c;

	i = 0;
	r = 0;
	buff = (char *)malloc(10000);
	if (!buff)
		return (-1);
	r = read(0, &c, 1);
	while (r && c != '\n' && c != '\0')
	{
		buff[i] = c;
		i++;
		r = read(0, &c, 1);
	}
	buff[i] = '\n';
	buff[++i] = '\0';
	*line = buff;
	return (r);
}

static void	help_h_doc(char *line, t_bns *d, int tmp_fd)
{
	while (get_nline(&line))
	{
		if (!line)
			break ;
		if ((ft_strlen(d->av[2]) == ft_strlen(line) - 1) && !ft_strncmp(line,
				d->av[2], ft_strlen(d->av[2])))
		{
			free(line);
			break ;
		}
		ft_putstr_fd(line, tmp_fd);
		free(line);
	}
}

void	h_doc(t_bns *d)
{
	int		tmp_fd;
	int		stdin_fd;
	char	*line;

	line = NULL;
	tmp_fd = open(".hdoc.tmp", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (tmp_fd == -1)
		exit_errors(1, d);
	stdin_fd = dup(STDIN_FILENO);
	if (stdin_fd == -1)
	{
		close(tmp_fd);
		exit_errors(1, d);
	}
	help_h_doc(line, d, tmp_fd);
	close(stdin_fd);
	close(tmp_fd);
}
