/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_export.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/05/03 17:41:45 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_printed(t_envp *node, t_envp *memory)
{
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
		if (!is_printed(env) && difference < 0)
		{
			sml = env;
		}
		env = env->next;
	}
	if (!is_printed(sml))
	{
		ft_lstadd_back_v2(memory, ft_lstnew_v2(sml->key, NULL));
		return (sml);
	}
	return (NULL);
}

void	print_export(void)
{
	t_envp	*printed;


}

void	b_export(char **args)
{
	if (args[0] == NULL)
	{
		print_export();
	}
	else
	{

	}
}
