/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 12:52:21 by flaltens          #+#    #+#             */
/*   Updated: 2026/01/24 15:41:02 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

//0 = stdin, 1 = stdout, 2 = stderror

static void	child_process(char *cmdline, char **cmds, char **envp, int *pfd)
{
	dup2(pfd[1], 1);
	close(pfd[0]);
	close(pfd[1]);
	execute(cmdline, cmds, envp);
}

static void	create_child(char *cmdline, char **cmds, char **envp, int *pfd)
{
	pid_t	child;

	child = fork();
	if (child == -1)
	{
		free(cmdline);
		free_array(cmds);
		perror_exit("create_child fork-error");
	}
	if (child == 0)
		child_process(cmdline, cmds, envp, pfd);
	waitpid(child, NULL, 0);
	dup2(pfd[0], 0);
	close(pfd[0]);
	close(pfd[1]);
}

static void	create_child_args(char *arg, char **envp)
{
	char	*path;
	char	**cmds;
	int		pfd[2];

	cmds = ft_split(arg, ' ');
	if (cmds == NULL)
		error_exit("ft_split failed!\n", 0);
	path = set_path(arg, cmds, envp);
	if (pipe(pfd) == -1)
	{
		free(path);
		free_array(cmds);
		perror_exit("create_child pipe-error");
	}
	create_child(path, cmds, envp, pfd);
	free(path);
	free_array(cmds);
}

int	main(int argc, char **argv, char **envp)
{
	int		i;
	int		fdin;
	int		fdout;

	if (argc < 5)
		error_exit("Bad Argument Amount!\n", 0);
	check_files(argv[1], argv[argc - 1]);
	i = 2;
	fdin = open(argv[1], O_RDONLY);
	if (fdin == -1)
		perror_exit("main open-error!\n");
	fdout = open(argv[argc - 1], O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if (fdout == -1)
	{
		close(fdin);
		perror_exit("main open-error!\n");
	}
	dup2(fdin, 0);
	dup2(fdout, 1);
	close(fdin);
	close(fdout);
	while (i < argc - 2)
		create_child_args(argv[i++], envp);
	return (final_run(argv[i], envp));
}
