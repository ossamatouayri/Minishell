/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 18:41:27 by blessed           #+#    #+#             */
/*   Updated: 2025/05/16 11:34:09 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	rotater(t_cmdl **cmdl)
{
	t_cmdl	*last;
	t_cmdl	*tmp;

	tmp = *cmdl;
	last = ft_lstlast(*cmdl);
	last->next = *cmdl;
	*cmdl = (*cmdl)->next;
	tmp->next = NULL;
}

int	is_there_cmd(t_cmdl *cmdl)
{
	while (cmdl)
	{
		printf ("-> %s\n", cmdl->content[0]);
		if (cmdl->type == e_cmd || cmdl->type == e_builtin)
		{
			return (TRUE);
		}
		cmdl = cmdl->next;
	}
	return (FALSE);
}

void	sorter(t_cmdl **cmdl)
{
	if (is_there_cmd(*cmdl) == TRUE)
	{
		printf ("hi\n");
		while ((*cmdl)->type != e_cmd && (*cmdl)->type != e_builtin)
		{
			// printf ("hi\n");
			rotater (cmdl);
		}
	}
}
