/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 10:44:12 by obouchou          #+#    #+#             */
/*   Updated: 2025/06/05 20:28:36 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

static t_bns	clean_struct(void)
{
	t_bns	d;

	d.ac = -1;
	d.av = NULL;
	d.envp = NULL;
	d.h_doc = 0;
	d.cmd_options = NULL;
	d.child = -1;
	d.infile = -1;
	d.outfile = -1;
	d.pipe = NULL;
	d.cmd_path = NULL;
	d.nb_cmd = -1;
	d.pids = NULL;
	return (d);
}

static void	generate_pipes(t_bns *d)
{
	int	i;

	i = 0;
	while (i < d->nb_cmd - 1)
	{
		if (pipe(d->pipe + 2 * i) == -1)
			my_perror("error pipe\n");
		i++;
	}
}

t_bns	init_things(int ac, char **av, char **envp)
{
	t_bns	d;

	d = clean_struct();
	d.envp = envp;
	d.ac = ac;
	d.av = av;
	if (!ft_strncmp("here_doc", av[1], 9))
		d.h_doc = 1;
	get_infile(&d);
	get_outfile(&d);
	d.nb_cmd = ac - 3 - d.h_doc;
	d.pids = malloc(sizeof(pid_t) * d.nb_cmd);
	if (!d.pids)
		my_perror("error_malloc");
	d.pipe = malloc(sizeof(int) * 2 * (d.nb_cmd - 1));
	if (!d.pipe)
		my_perror("error_malloc");
	generate_pipes(&d);
	return (d);
}
