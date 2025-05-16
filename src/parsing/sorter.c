/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 18:41:27 by blessed           #+#    #+#             */
/*   Updated: 2025/05/16 15:04:26 by ostouayr         ###   ########.fr       */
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
		// printf ("hi\n");
		while ((*cmdl)->type != e_cmd && (*cmdl)->type != e_builtin)
		{
			// printf ("hi\n");
			rotater (cmdl);
		}
	}
}
