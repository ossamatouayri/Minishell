/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_export.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/05/10 12:04:34 by aabouriz         ###   ########.fr       */
=======
/*   Updated: 2025/05/19 23:20:47 by blessed          ###   ########.fr       */
>>>>>>> nameless
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_printed(t_envp *node, t_envp **memory)
{
	t_envp	*iter;

	if (!node || !memory)
		return (0);
	iter = *memory;
	while (iter)
	{
		if (ft_strcmp(iter->key, node->key) == 0)
			return (1);
		iter = iter->next;
	}
	return (0);
}

t_envp	*smallest_env(t_envp *env, t_envp **memory)
{
	t_envp	*sml;
	int		diff;

	if (!env)
		return (NULL);
	while (env && is_printed(env, memory))
		env = env->next;
	if (!env)
		return (NULL);
	sml = env;
	while (env)
	{
		diff = ft_strncmp(env->key, sml->key, ft_strlen(sml->key) + 1);
		if (!is_printed(env, memory) && diff < 0)
			sml = env;
		env = env->next;
	}
	if (!is_printed(sml, memory))
	{
		ft_lstadd_back_env(memory, ft_lstnew_env(ft_strdupm(sml->key), NULL));
		return (sml);
	}
	return (NULL);
}

void	print_export(void)
{
	t_envp	*node;
	t_envp	*memory;

	memory = NULL;
	node = NULL;
	node = smallest_env(gob.envlst, &memory);
	while (node)
	{
		printf ("declare -x %s", node->key);
		if (node->value)
		{
			if (!*node->value)
				printf ("=\"\"");
			else
				printf ("=\"%s\"", node->value);
		}
		printf ("\n");
		node = smallest_env(gob.envlst, &memory);
	}
	ft_lstclear_env(&memory);
}

void	b_export(char **args)
{
	int	iter;

	iter = 0;
	gob.exit_statu = 0;
	if (args[0] == NULL)
	{
		print_export();
	}
	else
	{
		while (args[iter])
		{
			update_env(args[iter]);
			iter++;
		}
	}
}
