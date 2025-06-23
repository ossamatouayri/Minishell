/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reserved_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 13:00:30 by aabouriz          #+#    #+#             */
/*   Updated: 2025/06/23 13:40:55 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*use_reserved_path(int is_env_empty)
{
	static int	use_or_not = 0;

	if (is_env_empty != -1)
		use_or_not = is_env_empty;
	if (use_or_not)
	{
		return (\
			"/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin"\
			);
	}
	return (NULL);
}

void	paths_line_handler(char **paths_line, char *cmd)
{
	if (*paths_line == NULL)
	{
		*paths_line = use_reserved_path(-1);
		if (*paths_line == NULL)
			ft_cerror(cmd, ": command not found", 127, 1);
	}
}
