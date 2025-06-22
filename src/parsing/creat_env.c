/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   creat_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 14:27:21 by ostouayr          #+#    #+#             */
/*   Updated: 2025/06/07 16:56:05 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*find_value(char *env)
{
	int		i;
	char	*value;
	int		len;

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

void	creat_env(char **envp)
{
	int		i;
	t_envp	*node;

	char (*key), (*value), (*cwd);
	cwd = getcwd(NULL, 0);
	i = 0;
	if (envp[0] == NULL)
	{
		key = ft_strdupm("PWD");
		value = cwd;
		node = ft_lstnew_env(key, value);
		ft_env(node, 0);
		key = ft_strdupm("OLDPWD");
		value = NULL;
		node = ft_lstnew_env(key, value);
		ft_env(node, 0);
		key = ft_strdupm("SHLVL");
		value = "1";
		node = ft_lstnew_env(key, value);
		ft_env(node, 0);
	}
	while (envp[i])
	{
		key = find_key(envp[i]);
		value = find_value(envp[i]);
		node = ft_lstnew_env(key, value);
		ft_env(node, 0);
		i++;
	}
}

int	len_to_equal(char *envp)
{
	int	i;

	i = 0;
	while (envp[i] && envp[i] != '=')
		i++;
	return (i);
}

char	*find_key(char *envp)
{
	int		i;
	int		len;
	char	*key;

	i = 0;
	len = len_to_equal(envp);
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

int	len_to_dollar(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$' || str[i] == '\'' || str[i] == '\"')
			return (i);
		i++;
	}
	return (i);
}
