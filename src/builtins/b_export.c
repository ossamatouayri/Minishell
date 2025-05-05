/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_export.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/05/05 20:56:09 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_printed(t_envp *node, t_envp *memory)
{
	if (!node || !memory)
		return (0);
	while (memory)
	{
		if (node->key == memory->key)
			return (1);
		memory = memory->next;
	}
	return (0);
}

t_envp	*smallest_env(t_envp *env, t_envp **memory)
{
	t_envp	*sml;
	int		difference;

	if (!env)
		return (NULL);
	sml = env;
	while (env)
	{
		difference = ft_strncmp(env->key, sml->key, ft_strlen(sml->key) + 1);
		if (!is_printed(env, *memory) && difference < 0)
		{
			sml = env;
		}
		env = env->next;
	}
	if (!is_printed(sml, *memory))
	{
		ft_lstadd_back_env(memory, ft_lstnew_env(sml->key, NULL));
		return (sml);
	}
	return (NULL);
}

void	print_export(void)
{
	t_envp	*node;
	t_envp	*memory;

	node = smallest_env(global_ob.list_envs, &memory);
	while (node)
	{
		printf ("declare -x %s=", node->key);
		if (!*node->value)
			printf ("\"\"");
		else if (node->value)
			printf ("%s", node->value);
		printf ("\n");
		node = smallest_env(global_ob.list_envs, &memory);
	}
}

void	b_export(char **args)
{
	if (args[0] == NULL)
	{
		print_export();
		global_ob.exit_statu = 0;
	}
	global_ob.exit_statu = 1;
}
