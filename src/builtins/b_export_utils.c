/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   b_export_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aabouriz <aabouriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/07 15:41:23 by blessed           #+#    #+#             */
/*   Updated: 2025/05/07 10:53:14 by aabouriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	update_env(char *arg)
{
	int	len_to_plus;
	int	len_to_equal;
	t_envp	*node;
	char	*key;

	if (!ft_isalnum(arg[0]) || ft_isdigit(arg[0]))
	{
		ft_putendl_fd("Error: export: non valid identifier", 2);
		global_ob.exit_statu = 1;
		return ;
	}
	len_to_plus = ft_strlento(arg, '+');
	len_to_equal = ft_strlento(arg, '=');
	if (len_to_plus != -1)
	{
		if (!ft_str_isalnum(arg, len_to_plus) || arg[len_to_plus + 1] != '=')
		{
			ft_putendl_fd("Error: export: non valid identifier", 2);
			global_ob.exit_statu = 1;
			return ;
		}
		key = ft_strndup(arg, len_to_plus);
		node = get_env_node(key);
		if (!node)
			ft_lstadd_back_env(&global_ob.list_envs, ft_lstnew_env(key, arg + len_to_equal + 1));
		else
			node->value = ft_strjoin(node->value, arg + len_to_equal + 1);
	}
	else if (len_to_equal != -1)
	{
		if (!ft_str_isalnum(arg, len_to_equal))
		{
			ft_putendl_fd("Error: export: non valid identifier", 2);
			global_ob.exit_statu = 1;
			return ;
		}
		key = ft_strndup(arg, len_to_equal);
		node = get_env_node(key);
		if (!node)
			ft_lstadd_back_env(&global_ob.list_envs, ft_lstnew_env(ft_strndup(arg, len_to_equal), arg + len_to_equal + 1));
		else
			node->value = ft_strdup(arg + len_to_equal + 1);
	}
	else
	{
		if (!ft_str_isalnum(arg, ft_strlen(arg)))
		{
			ft_putendl_fd("Error: export: non valid identifier", 2);
			global_ob.exit_statu = 1;
			return ;
		}
		key = ft_strdup(arg);
		printf ("-> %s\n", key);
		node = get_env_node(key);
		if (!node)
			ft_lstadd_back_env(&global_ob.list_envs, ft_lstnew_env(key, NULL));
	}
}
