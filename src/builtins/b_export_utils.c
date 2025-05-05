/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_export_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/04/28 18:54:46 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char *find_key(char *envp)
{
	int i;
	int len;
	char *key;

	i = 0;
	len  = len_to_equal(envp);
	key = malloc(len + 1);
	if (!key)
		return (NULL);
	while (i < len)
	{
		key[i] = envp[i];
		i++;
	}
	key[i] = '\0';
	return (key);
}

char *find_value(char *env)
{
	int i;
	char *value;
	int len;

	i = 0;
	env = env + len_to_equal(env);
	if (*env && *env == '=')
		env = env + 1;
	len = ft_strlen(env);
	value = malloc(len + 1);
	if (!value)
		return (NULL);
	while (i < len)
	{
		value[i] = env[i];
		i++;
	}
	value[i] = '\0';
	return (value);
}

void creat_export(char **envp, t_envp **list_envs)
{
	int i;
	t_envp *node;
	char *key;
	char *value;

	i = 0;
	while (envp[i])
	{
		key = find_key(envp[i]);
		value = find_value(envp[i]);
		node = ft_lstnew_env(key, value);
		ft_lstadd_back_env(list_envs, node);
		i++;
	}
}
