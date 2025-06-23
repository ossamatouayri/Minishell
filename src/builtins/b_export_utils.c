/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_export_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ostouayr <ostouayr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/06/23 14:00:46 by ostouayr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	add_to_value(char *arg, int ltp, int lte)
{
	t_envp	*node;
	char	*key;
	char	*val;

	if (!ft_str_isalnum(arg, ltp) || arg[ltp + 1] != '=')
	{
		ft_putendl_fd("Error: export: non valid identifier", 2);
		g_exit_statu = 1;
		return ;
	}
	key = ft_strndupm(arg, ltp);
	node = get_env_node(key);
	if (!node)
	{
		ft_env(ft_lstnew_env(key, ft_strdupm(arg + lte + 1)), 0);
	}
	else
	{
		val = node->value;
		free (key);
		node->value = ft_strjoinm(node->value, arg + lte + 1);
		if (val)
			free (val);
	}
}

void	change_value(char *arg, int lte)
{
	t_envp	*node;
	char	*key;

	if (!ft_str_isalnum(arg, lte))
	{
		ft_putendl_fd("Error: export: non valid identifier", 2);
		g_exit_statu = 1;
		return ;
	}
	key = ft_strndupm(arg, lte);
	node = get_env_node(key);
	if (!node)
	{
		ft_env(ft_lstnew_env(key, ft_strdupm(arg + lte + 1)), 0);
	}
	else
	{
		if (node->value)
			free (node->value);
		free (key);
		node->value = ft_strdupm(arg + lte + 1);
	}
}

void	creat_var(char *arg)
{
	t_envp	*node;
	char	*key;

	if (!ft_str_isalnum(arg, ft_strlen(arg)))
	{
		printf ("-> %s\n", arg);
		ft_putendl_fd("Error: export: non valid identifier", 2);
		g_exit_statu = 1;
		return ;
	}
	key = ft_strdupm(arg);
	node = get_env_node(key);
	if (!node)
		ft_env(ft_lstnew_env(key, NULL), 0);
}

void	update_env(char *arg)
{
	int		ltp;
	int		lte;

	if (!ft_isalnum(arg[0]) || ft_isdigit(arg[0]))
	{
		printf ("-> %s\n", arg);
		ft_putendl_fd("Error: export: non valid identifier", 2);
		g_exit_statu = 1;
		return ;
	}
	ltp = ft_strlento(arg, '+');
	lte = ft_strlento(arg, '=');
	if (ltp != -1)
		add_to_value(arg, ltp, lte);
	else if (lte != -1)
		change_value(arg, lte);
	else
		creat_var(arg);
}
