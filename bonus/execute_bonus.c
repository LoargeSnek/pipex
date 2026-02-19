/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 14:01:49 by flaltens          #+#    #+#             */
/*   Updated: 2026/01/20 14:27:45 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

static char	*custom_join(char *path, char *cmd)
{
	char	*new_path;
	int		i;
	int		j;

	if (!path)
		return (NULL);
	new_path = (char *)malloc(ft_strlen(path) + ft_strlen(cmd) + 1);
	if (!new_path)
	{
		free(path);
		return (NULL);
	}
	i = 0;
	j = 0;
	while (path[i] != '\0')
	{
		new_path[i] = path[i];
		i++;
	}
	while (cmd[j] != '\0')
		new_path[i++] = cmd[j++];
	new_path[i] = '\0';
	free(path);
	return (new_path);
}

static char	*pinpoint_path(char *cmd, char **p_paths)
{
	int		i;
	char	*path;

	i = 0;
	while (p_paths[i] != NULL)
	{
		path = ft_strjoin(p_paths[i], "/");
		path = custom_join(path, cmd);
		if (!path)
		{
			free_array(p_paths);
			return (NULL);
		}
		if (access(path, F_OK) == 0)
		{
			free_array(p_paths);
			return (path);
		}
		free(path);
		i++;
	}
	free_array(p_paths);
	return (NULL);
}

char	*find_path(char *cmd, char **envp)
{
	int		i;
	char	**possible_paths;

	i = 0;
	while (envp[i] != NULL)
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			break ;
		i++;
	}
	if (envp[i] == NULL)
		return (NULL);
	possible_paths = ft_split(envp[i] + 5, ':');
	if (possible_paths == NULL)
		return (NULL);
	return (pinpoint_path(cmd, possible_paths));
}

void	execute(char *cmdline, char **cmds, char **envp)
{
	if (execve(cmdline, cmds, envp) == -1)
	{
		free(cmdline);
		free_array(cmds);
		error_exit("execve failed!\n", 0);
	}
}
