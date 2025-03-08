/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_by_operators.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 13:36:40 by blessed           #+#    #+#             */
/*   Updated: 2025/03/08 18:30:20 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	find_op(char *line)
{
	size_t	idx;

	idx = 0;
	while (line[idx] != 0)
	{
		if (ft_strncmp(line, " || ", 5) == 0)
			return (idx);
		else if (ft_strncmp(line, " && ", 5) == 0)
			return (idx);
		idx++;
	}
	return (NOT_FOUND);
}

t_cmdl	*ft_split_by_op(char *line)
{
	char	*cmd;
	int		pos;
	t_cmdl	*cmds;
	char	*saver;

	pos = find_op(line);
	while (pos != NOT_FOUND)
	{
		cmd = ft_substr(line, 0, pos);
		if (*cmd != '\0')
			ft_lstadd_back(&cmds, ft_lstnew(ft_split(line, ' '), 0, 0));
		saver = line;
		line = ft_substr(line, pos + 4, ft_strlen(line));
		pos = find_op(line);
		free(cmd);
		free (saver);
	}
	if (*line != '\0')
		ft_lstadd_back(&cmds, ft_lstnew(ft_split(line, ' '), 0, 0));
	return (cmds);
}
