/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_by_operators.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blessed <blessed@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 13:36:40 by blessed           #+#    #+#             */
/*   Updated: 2025/03/08 17:22:27 by blessed          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	find_op(char *line)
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
}

t_cmdl	*ft_split_by_op(char *line)
{
	char	*cmd;
	int		pos;
	t_cmdl *cmds;

	pos = find_op(line);
	while (pos)
	{
		cmd = ft_substr(line, 0, pos);
		if (*cmd != 0)
			ft_lstadd_back(&cmds, ft_lstnew(ft_split(line, ' '), 0, 0));
		ft_erase(line, 0, pos + 4);
	}
	if (*line != 0)
		ft_lstadd_back(&cmds, ft_lstnew(ft_split(line, ' '), 0, 0));
	return (cmds);
}
