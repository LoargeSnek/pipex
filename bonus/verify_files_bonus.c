/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   verify_files_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 13:06:06 by flaltens          #+#    #+#             */
/*   Updated: 2026/01/20 13:09:07 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	check_files(char *in, char *out)
{
	int	c;

	c = 0;
	c += access(in, R_OK);
	if (access(out, F_OK) == 0)
		c += access(out, W_OK);
	if (c != 0)
		error_exit("Files don't exist or have bad Permissions!\n", 0);
}
