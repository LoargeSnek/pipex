/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 12:50:19 by flaltens          #+#    #+#             */
/*   Updated: 2026/01/24 15:38:32 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H

# include "libft/libft.h"
# include <unistd.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <fcntl.h>
# include <stdio.h>

//error_handler.c
void	error_exit(char *msg, int e);
void	perror_exit(char *msg);
void	free_array(char **arr);

//verify_files.c
void	check_files(char *in, char *out);

//execute.c
void	execute(char *cmdline, char **cmds, char **envp);
char	*find_path(char *cmd, char **envp);

//final_run.c
int		final_run(char *arg, char **envp);
char	*set_path(char *arg, char **cmds, char **envp);

#endif
