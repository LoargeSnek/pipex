/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   final_run_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 16:34:32 by flaltens          #+#    #+#             */
/*   Updated: 2026/01/24 16:34:34 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

static void	f_child_process(char *cmdline, char **cmds, char **envp, int *pfd)
{
	close(pfd[0]);
	close(pfd[1]);
	execute(cmdline, cmds, envp);
}

static pid_t	make_final_child(char *cmdline, char **cmds)
{
	pid_t	child;

	child = fork();
	if (child == -1)
	{
		free(cmdline);
		free_array(cmds);
		perror_exit("create_child fork-error");
	}
	return (child);
}

static int	final_child(char *cmdline, char **cmds, char **envp)
{
	pid_t	child;
	int		pfd[2];
	int		status;

	if (pipe(pfd) == -1)
	{
		free(cmdline);
		free_array(cmds);
		perror_exit("create_child pipe-error");
	}
	child = make_final_child(cmdline, cmds);
	if (child == 0)
		f_child_process(cmdline, cmds, envp, pfd);
	waitpid(child, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	dup2(pfd[0], 0);
	close(pfd[0]);
	close(pfd[1]);
	return (0);
}

char	*set_path(char *arg, char **cmds, char **envp)
{
	char	*path;

	if (access(arg, F_OK) == 0)
	{
		path = ft_strdup(arg);
		if (!path)
		{
			free_array(cmds);
			error_exit("final_run ft_strdup-error!\n", 0);
		}
	}
	else
	{
		path = find_path(cmds[0], envp);
		if (!path)
		{
			free_array(cmds);
			error_exit("find_path failed!\n", 0);
		}
	}
	return (path);
}

int	final_run(char *arg, char **envp)
{
	char	*path;
	char	**cmds;
	int		ret;

	cmds = ft_split(arg, ' ');
	if (cmds == NULL)
		error_exit("ft_split failed!\n", 0);
	path = set_path(arg, cmds, envp);
	ret = final_child(path, cmds, envp);
	free(path);
	free_array(cmds);
	return (ret);
}
