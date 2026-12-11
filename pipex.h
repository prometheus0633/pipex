/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/30 06:21:50 by obouchou          #+#    #+#             */
/*   Updated: 2025/02/11 17:54:35 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

//***************** LIBRARIES *********************** */

# include "libft/libft.h"
# include <errno.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>
// **************** FUNCTIONS **************************/

void	ft_perror(void);
void	ft_free(char **str);
char	*get_path(char *cmd, char **envp);
void	exec(char *av, char **envp);
int		ft_strcmp(const char *s1, const char *s2);
void	check_scripts(char **cmd);
void	my_perror(char *str);

#endif
