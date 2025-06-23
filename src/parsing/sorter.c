/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/15 18:41:27 by blessed           #+#    #+#             */
/*   Updated: 2025/06/23 18:03:11 by ostouayr         ###   ########.fr       */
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
		while ((*cmdl)->type != e_cmd && (*cmdl)->type != e_builtin)
		{
			rotater (cmdl);
		}
	}
}

void	reserve_env(char *cwd)
{
	t_envp	*node;
	char	*key;
	char	*value;

	use_reserved_path(1);
	key = ft_strdupm("PWD");
	value = cwd;
	node = ft_lstnew_env(key, value);
	ft_env(node, 0);
	key = ft_strdupm("OLDPWD");
	value = NULL;
	node = ft_lstnew_env(key, value);
	ft_env(node, 0);
	key = ft_strdupm("SHLVL");
	value = ft_strdupm("1");
	node = ft_lstnew_env(key, value);
	ft_env(node, 0);
}

void	transform_array(char **content)
{
	int	i;

	i = 1;
	while (content[i])
	{
		content[i] = NULL;
		i++;
	}
}
