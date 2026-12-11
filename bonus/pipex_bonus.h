/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 10:32:17 by obouchou          #+#    #+#             */
/*   Updated: 2025/02/11 18:35:36 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H

# include "../libft/libft.h"
# include <errno.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

typedef struct s_bns
{
	char	**envp;
	char	**av;
	int		ac;
	int		h_doc;
	int		infile;
	int		outfile;
	int		*pipe;
	int		nb_cmd;
	int		child;
	pid_t	*pids;
	char	**cmd_options;
	char	*cmd_path;
}			t_bns;

void		my_perror(char *str);
t_bns		init_things(int ac, char **av, char **envp);
void		close_fds(t_bns *d);
void		get_infile(t_bns *d);
void		get_outfile(t_bns *d);
void		h_doc(t_bns *d);
char		*get_path(char *cmd, t_bns *d);
t_bns		init_things(int ac, char **av, char **envp);
void		ft_free(char **str);
int			ft_strcmp(const char *s1, const char *s2);
void		ft_perror(void);
void		input(t_bns *d);
void		exit_errors(int exit_status, t_bns *d);

#endif